#include <inttypes.h>

#ifdef STL_UNORDERED
    #include <unordered_map>
    #define MAPNAME std::unordered_map
    #define EXTRAARGS
#elif defined(PHMAP_FLAT)
    #include "parallel_hashmap/phmap.h"
    #define MAPNAME phmap::flat_hash_map
    #define NMSP phmap
    #define EXTRAARGS
#else
    #include "parallel_hashmap/phmap.h"

    #if 1
        #include <mutex>
        #define MTX std::mutex
    #elif 0
        // Abseil's mutexes are very efficient (at least on windows)
        #include "absl/synchronization/mutex.h"
        #define MTX phmap::AbslMutex
    #elif 1
        #include <boost/thread/locks.hpp>
        #if 1
            #include <boost/thread/mutex.hpp>
            #define MTX boost::mutex // faster if all we do is exclusive locks like this bench
        #else
            #include <boost/thread/shared_mutex.hpp>
            #define MTX boost::upgrade_mutex 
        #endif
    #elif 1
        #include <windows.h>
        class srwlock {
            SRWLOCK _lock;
        public:
            srwlock()     { __builtin_trap() /* STUB: not implemented */; }
            void lock()   { __builtin_trap() /* STUB: not implemented */; }
            void unlock() { __builtin_trap() /* STUB: not implemented */; }
        };
        #define MTX srwlock
    #else
        // spinlocks - slow!
        #include <atomic>
        class spinlock {
            std::atomic_flag flag = ATOMIC_FLAG_INIT;
        public:
            void lock()   { __builtin_trap() /* STUB: not implemented */; }
            void unlock() { __builtin_trap() /* STUB: not implemented */; }
        };
        #define MTX spinlock
    #endif

    #define MAPNAME phmap::parallel_flat_hash_map
    #define NMSP phmap

    #define MT_SUPPORT 1
    #if MT_SUPPORT == 1
        // create the parallel_flat_hash_map without internal mutexes, for when 
        // we programatically ensure that each thread uses different internal submaps
        // --------------------------------------------------------------------------
        #define EXTRAARGS , NMSP::priv::hash_default_hash<K>, \
                            NMSP::priv::hash_default_eq<K>, \
                            std::allocator<std::pair<const K, V>>, 4, NMSP::NullMutex
    #elif MT_SUPPORT == 2
        // create the parallel_flat_hash_map with internal mutexes, for when 
        // we read/write the same parallel_flat_hash_map from multiple threads, 
        // without any special precautions.
        // --------------------------------------------------------------------------
        #define EXTRAARGS , NMSP::priv::hash_default_hash<K>, \
                            NMSP::priv::hash_default_eq<K>, \
                            std::allocator<std::pair<const K, V>>, 4, MTX
    #else
        #define EXTRAARGS
    #endif
#endif

#define phmap_xstr(s) phmap_str(s)
#define phmap_str(s) #s

template <class K, class V>
using HashT      = MAPNAME<K, V EXTRAARGS>;

using hash_t     = HashT<int64_t, int64_t>;
using str_hash_t = HashT<const char *, int64_t>;

const char *program_slug = phmap_xstr(MAPNAME); // "_4";

#include <cassert>
#include <ctime>
#include <cstring>
#include <cstdlib>
#include <cstdio>
#include <cmath>
#include <thread>  
#include <chrono>
#include <ostream>
#include "parallel_hashmap/meminfo.h"
#include <vector>
using std::vector;

int64_t _abs(int64_t x) { __builtin_trap() /* STUB: not implemented */; }

#ifdef _MSC_VER
    #pragma warning(disable : 4996)
#endif  // _MSC_VER

// --------------------------------------------------------------------------
class Timer 
{
    typedef std::chrono::high_resolution_clock high_resolution_clock;
    typedef std::chrono::milliseconds milliseconds;

public:
    explicit Timer(bool run = false) { __builtin_trap() /* STUB: not implemented */; }
    void reset() { __builtin_trap() /* STUB: not implemented */; }

    milliseconds elapsed() const
    { __builtin_trap() /* STUB: not implemented */; }

private:
    high_resolution_clock::time_point _start;
};


// --------------------------------------------------------------------------
//  from: https://github.com/preshing/RandomSequence
// --------------------------------------------------------------------------
class RSU
{
private:
    unsigned int m_index;
    unsigned int m_intermediateOffset;

    static unsigned int permuteQPR(unsigned int x)
    { __builtin_trap() /* STUB: not implemented */; }

public:
    RSU(unsigned int seedBase, unsigned int seedOffset)
    {
        m_index = permuteQPR(permuteQPR(seedBase) + 0x682f0161);
        m_intermediateOffset = permuteQPR(permuteQPR(seedOffset) + 0x46790905);
    }

    unsigned int next()
    { __builtin_trap() /* STUB: not implemented */; }
};

// --------------------------------------------------------------------------
char * new_string_from_integer(uint64_t num)
{ __builtin_trap() /* STUB: not implemented */; }

// --------------------------------------------------------------------------
template <class T> 
void _fill(vector<T> &v)
{ __builtin_trap() /* STUB: not implemented */; }

// --------------------------------------------------------------------------
template <class T> 
void _shuffle(vector<T> &v)
{ __builtin_trap() /* STUB: not implemented */; }

// --------------------------------------------------------------------------
template <class T, class HT>
Timer _fill_random(vector<T> &v, HT &hash)
{ __builtin_trap() /* STUB: not implemented */; }

// --------------------------------------------------------------------------
void out(const char* test, int64_t cnt, const Timer &t, bool  = false)
{ __builtin_trap() /* STUB: not implemented */; }

// --------------------------------------------------------------------------
void outmem(const char*, int64_t cnt, uint64_t mem, bool final = false)
{ __builtin_trap() /* STUB: not implemented */; }

static bool all_done = false;
static int64_t s_num_keys[16] = { 0 };
static int64_t loop_idx = 0;
static int64_t inner_cnt = 0;
static const char *test = "random";

// --------------------------------------------------------------------------
template <class HT>
void _fill_random_inner(int64_t cnt, HT &hash, RSU &rsu)
{ __builtin_trap() /* STUB: not implemented */; }

// --------------------------------------------------------------------------
template <class HT>
void _fill_random_inner_mt(int64_t cnt, HT &hash, RSU &rsu)
{ __builtin_trap() /* STUB: not implemented */; }

// --------------------------------------------------------------------------
size_t total_num_keys()
{ __builtin_trap() /* STUB: not implemented */; }
    
// --------------------------------------------------------------------------
template <class HT>
Timer _fill_random2(int64_t cnt, HT &hash)
{ __builtin_trap() /* STUB: not implemented */; }

// --------------------------------------------------------------------------
template <class T, class HT>
Timer _lookup(vector<T> &v, HT &hash, size_t &num_present)
{ __builtin_trap() /* STUB: not implemented */; }

// --------------------------------------------------------------------------
template <class HT>
Timer _traverse_empty(int64_t capacity, HT& hash)
{ __builtin_trap() /* STUB: not implemented */; }

// --------------------------------------------------------------------------
template <class T, class HT>
Timer _delete(vector<T> &v, HT &hash)
{ __builtin_trap() /* STUB: not implemented */; }

// --------------------------------------------------------------------------
void memlog()
{ __builtin_trap() /* STUB: not implemented */; }


// --------------------------------------------------------------------------
int main(int argc, char ** argv)
{ __builtin_trap() /* STUB: not implemented */; }
