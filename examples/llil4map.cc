// ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
// llil4map.cc (new chunking variant)
// https://www.perlmonks.com/?node_id=11149643
// A phmap::parallel_flat_hash_map demonstration.
//    By Mario Roy, March 31, 2024
//    Based on llil3m.cpp  https://perlmonks.com/?node_id=11149482
//    Original challenge   https://perlmonks.com/?node_id=11147822
//         and summary     https://perlmonks.com/?node_id=11150293
//    Other demonstrations https://perlmonks.com/?node_id=11149907
//
// Further changes after original version in this repository by Gregory Popovitch
// ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
// OpenMP Little Book - https://nanxiao.gitbooks.io/openmp-little-book
//
// Obtain the parallel hashmap library (required dependency):
//    git clone --depth=1 https://github.com/greg7mdp/parallel-hashmap
//
// Compile on Linux (clang++ or g++):
//    clang++ -o llil4map -std=c++20 -fopenmp -Wall -O3 llil4map.cc -I./parallel-hashmap
//
// On macOS, use g++-12 from https://brew.sh (installation: brew install gcc@12).
// The g++ command also works with mingw C++ compiler (https://sourceforge.net/projects/mingw-w64)
// that comes bundled with Strawberry Perl (C:\Strawberry\c\bin\g++.exe).
//
// Obtain gen-llil.pl and gen-long-llil.pl from https://perlmonks.com/?node_id=11148681
//    perl gen-llil.pl big1.txt 200 3 1
//    perl gen-llil.pl big2.txt 200 3 1
//    perl gen-llil.pl big3.txt 200 3 1
//    perl gen-long-llil.pl long1.txt 600
//    perl gen-long-llil.pl long2.txt 600
//    perl gen-long-llil.pl long3.txt 600
//
// To make random input, obtain shuffle.pl from https://perlmonks.com/?node_id=11149800
//    perl shuffle.pl big1.txt >tmp && mv tmp big1.txt
//    perl shuffle.pl big2.txt >tmp && mv tmp big2.txt
//    perl shuffle.pl big3.txt >tmp && mv tmp big3.txt
//
// Example run:  llil4map big1.txt big2.txt big3.txt >out.txt
// NUM_THREADS=3 llil4map ...
// ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

#include <cassert>
#include <cstdio>
#include <cstddef>
#include <cstdint>
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <compare>
#include <chrono>

#include <string>
#include <string_view>

#include <array>
#include <vector>

#include <thread>
#include <execution>
#include <atomic>

#include <iostream>
#include <iomanip>
#include <fstream>

#include <parallel_hashmap/phmap.h>

static_assert(sizeof(size_t) == sizeof(int64_t), "size_t too small, need a 64-bit compile");

// Specify 0/1 to use boost's parallel sorting algorithm; faster than __gnu_parallel::sort.
// https://www.boost.org/doc/libs/1_81_0/libs/sort/doc/html/sort/parallel.html
// This requires the boost header files: e.g. devpkg-boost bundle on Clear Linux.
// Note: Another option is downloading and unpacking Boost locally.
// (no need to build it because the bits we use are header file only)
#define USE_BOOST_PARALLEL_SORT 1

#if USE_BOOST_PARALLEL_SORT
    #pragma clang diagnostic push
    #pragma clang diagnostic ignored "-Wunused-parameter"
    #pragma clang diagnostic ignored "-Wshadow"

    #include <boost/sort/sort.hpp>

    #pragma clang diagnostic pop
#endif

#ifdef _OPENMP
    #include <omp.h>
#endif


class spinlock_mutex {
   // https://rigtorp.se/spinlock/
   // https://vorbrodt.blog/2019/02/12/fast-mutex/
public:
   void lock() noexcept { __builtin_trap() /* STUB: not implemented */; }
   void unlock() noexcept { __builtin_trap() /* STUB: not implemented */; }
private:
   alignas(4 * sizeof(std::max_align_t)) std::atomic_bool lock_ = false;
};

// ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

typedef uint32_t int_type;

// ---------------------------------------------------------------------------------------------
// Stores a string + a count
// For strings up to 11 bytes, total space used is 16 bytes (no wasted space in set)
// For larger strings, uses 16 bytes + strlen(string) + 1
//
// invariants
//    if extra[3], str is a valid string pointer
//    if !extra[3], the 12 bytes starting at (const char *)(&str) store a null_terminated string
// ---------------------------------------------------------------------------------------------
struct string_cnt {
   char *    str;
   char      extra[4];
   uint32_t  cnt;

   static constexpr size_t buffsz = sizeof(str) + sizeof(extra);

   string_cnt() : str{nullptr}, extra{0,0,0,0}, cnt{0} { __builtin_trap() /* STUB: not implemented */; }

   string_cnt(const char *s, uint32_t c = 0) : str(nullptr), cnt(c) { __builtin_trap() /* STUB: not implemented */; }

   ~string_cnt() { __builtin_trap() /* STUB: not implemented */; }

   string_cnt(const string_cnt& o) { __builtin_trap() /* STUB: not implemented */; }

   string_cnt(string_cnt&& o) noexcept { __builtin_trap() /* STUB: not implemented */; }

   string_cnt& operator=(const string_cnt& o) { __builtin_trap() /* STUB: not implemented */; }

   string_cnt& operator=(string_cnt&& o) noexcept { __builtin_trap() /* STUB: not implemented */; }

   std::strong_ordering operator<=>(const string_cnt& o) const { __builtin_trap() /* STUB: not implemented */; }
   bool operator==(const string_cnt& o) const { __builtin_trap() /* STUB: not implemented */; }

   std::size_t hash() const { __builtin_trap() /* STUB: not implemented */; }

   const char *get() const { __builtin_trap() /* STUB: not implemented */; }

private:
   void free() { __builtin_trap() /* STUB: not implemented */; }

   void set(const char *s) { __builtin_trap() /* STUB: not implemented */; }
};

namespace std {
   template<> struct hash<string_cnt> {
      std::size_t operator()(const string_cnt& v) const noexcept { __builtin_trap() /* STUB: not implemented */; };
   };
}

using string_cnt_vector_t = std::vector<string_cnt>;

// declare the type of the parallel_flat_hash_set with spinlock mutexes
using string_cnt_set_t = phmap::parallel_flat_hash_set<
   string_cnt,
   phmap::priv::hash_default_hash<string_cnt>,
   phmap::priv::hash_default_eq<string_cnt>,
   phmap::priv::Allocator<string_cnt>,
   12,
   spinlock_mutex
>;

// Mimic the Perl get_properties subroutine ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

// convert positive number from string to uint32_t
inline uint32_t fast_atoll64(const char* str)
{ __builtin_trap() /* STUB: not implemented */; }

// Helper function to find a character.
inline char* find_char(char* first, char* last, char c)
{ __builtin_trap() /* STUB: not implemented */; }

// Limit chunk size and line length.
inline constexpr size_t CHUNK_SIZE   = 32768;
inline constexpr size_t MAX_LINE_LEN = 255;

static int64_t get_properties(
   const char*        fname,     // in    : the input file name
   string_cnt_set_t&  set_ret)   // inout : the set to be updated
{ __builtin_trap() /* STUB: not implemented */; }

// Output subroutine ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

size_t divide_up(size_t dividend, size_t divisor)
{ __builtin_trap() /* STUB: not implemented */; }

static void out_properties(
   const int          nthds,     // in   : the number of threads
   string_cnt_vector_t&  vec)       // in   : the vector to output
{ __builtin_trap() /* STUB: not implemented */; }

typedef std::chrono::high_resolution_clock high_resolution_clock;
typedef std::chrono::high_resolution_clock::time_point time_point;
typedef std::chrono::milliseconds milliseconds;

double elaspe_time(time_point cend, time_point cstart) { __builtin_trap() /* STUB: not implemented */; }

// ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

int main(int argc, char* argv[])
{ __builtin_trap() /* STUB: not implemented */; }