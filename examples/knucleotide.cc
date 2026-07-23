// ------------------------------------------------------------------
// run with: knucleotide 0 < ../examples/knucleotide-input.txt
// ------------------------------------------------------------------
//
// output should be:
// 
// T 31.520
// A 29.600
// C 19.480
// G 19.400
// 
// AT 9.922
// TT 9.602
// TA 9.402
// AA 8.402
// GA 6.321
// TC 6.301
// TG 6.201
// GT 6.041
// CT 5.961
// AG 5.841
// CA 5.461
// AC 5.441
// CC 4.041
// CG 4.021
// GC 3.701
// GG 3.341
// 
// 54	GGT
// 24	GGTA
// 4	GGTATT
// 0	GGTATTTTAATT
// 0	GGTATTTTAATTTATAGT
// ------------------------------------------------------------------
#include <iostream>
#include <iomanip>
#include <cstdint>
#include <string>
#include <algorithm>
#include <map>
#include <thread>
#include <type_traits>
#include <cstring>
#include <array>
#include <vector>
#include <cassert>
#include <parallel_hashmap/phmap.h>

// ------------------------------------------------------------------
constexpr size_t thread_count = 4;

struct Cfg {
    unsigned char *to_char;
    unsigned char to_num[128];
    using Data = std::vector<unsigned char>;

    Cfg() { __builtin_trap() /* STUB: not implemented */; }
} const cfg;

// ------------------------------------------------------------------
template <size_t size>
struct Key
{
    // select type to use for 'data', if hash key can fit on 32-bit integer
    // then use uint32_t else use uint64_t.
    using Data = typename std::conditional<size<=16, uint32_t, uint64_t>::type;

    struct Hash {
        Data operator()(const Key& t)const{ __builtin_trap() /* STUB: not implemented */; }
    };

    Key() : _data(0) { __builtin_trap() /* STUB: not implemented */; }

    Key(const char *str) { __builtin_trap() /* STUB: not implemented */; }

    // initialize hash from input data
    void InitKey(const unsigned char *data) { __builtin_trap() /* STUB: not implemented */; }

    // updates the key with 1 byte
    void UpdateKey(const unsigned char data) { __builtin_trap() /* STUB: not implemented */; }

    // masks out excess information
    void MaskKey() { __builtin_trap() /* STUB: not implemented */; }

    // implicit casting operator to string
    operator std::string() const { __builtin_trap() /* STUB: not implemented */; }

    bool operator== (const Key& in) const { __builtin_trap() /* STUB: not implemented */; }
private:
    static constexpr Data _mask = ~(Data(-1) << (2 * size));
    Data _data;
};

// ------------------------------------------------------------------
template <size_t size, typename K = Key<size> >
using HashTable = phmap::flat_hash_map<K, unsigned, typename K::Hash>;

// ------------------------------------------------------------------
template <size_t size>
void Calculate(const Cfg::Data& input, size_t begin, HashTable<size>& table)
{ __builtin_trap() /* STUB: not implemented */; }

// ------------------------------------------------------------------
template <size_t size>
HashTable<size> CalculateInThreads(const Cfg::Data& input)
{ __builtin_trap() /* STUB: not implemented */; }

// ------------------------------------------------------------------
template <unsigned size>
void WriteFrequencies(const Cfg::Data& input)
{ __builtin_trap() /* STUB: not implemented */; }

// ------------------------------------------------------------------
template <unsigned size>
void WriteCount( const Cfg::Data& input, const char *text ) { __builtin_trap() /* STUB: not implemented */; }

// ------------------------------------------------------------------
int main()
{ __builtin_trap() /* STUB: not implemented */; }
