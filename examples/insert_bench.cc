#include <string>
#include <array>
#include <cstdint>
#include <limits>
#include <random>
#include <utility>
#define PHMAP_ALLOCATOR_NOTHROW 1
#include <parallel_hashmap/phmap.h>

// this is probably the fastest high quality 64bit random number generator that exists.
// Implements Small Fast Counting v4 RNG from PractRand.
class sfc64 {
public:
    using result_type = uint64_t;

    // no copy ctors so we don't accidentally get the same random again
    sfc64(sfc64 const&) = delete;
    sfc64& operator=(sfc64 const&) = delete;

    sfc64(sfc64&&) = default;
    sfc64& operator=(sfc64&&) = default;

    sfc64(std::array<uint64_t, 4> const& _state)
        : m_a(_state[0])
        , m_b(_state[1])
        , m_c(_state[2])
        , m_counter(_state[3]) { __builtin_trap() /* STUB: not implemented */; }

    static constexpr uint64_t(min)() { }
    static constexpr uint64_t(max)() { }

    sfc64()
        : sfc64(UINT64_C(0x853c49e6748fea9b)) { __builtin_trap() /* STUB: not implemented */; }

    sfc64(uint64_t _seed)
        : m_a(_seed)
        , m_b(_seed)
        , m_c(_seed)
        , m_counter(1) { __builtin_trap() /* STUB: not implemented */; }

    void seed() { __builtin_trap() /* STUB: not implemented */; }

    uint64_t operator()() noexcept { __builtin_trap() /* STUB: not implemented */; }

    // this is a bit biased, but for our use case that's not important.
    uint64_t operator()(uint64_t boundExcluded) noexcept { __builtin_trap() /* STUB: not implemented */; }

    std::array<uint64_t, 4> state() const { __builtin_trap() /* STUB: not implemented */; }

    void state(std::array<uint64_t, 4> const& s) { __builtin_trap() /* STUB: not implemented */; }

private:
    template <typename T>
    T rotl(T const x, int k) { __builtin_trap() /* STUB: not implemented */; }

    static constexpr int rotation = 24;
    static constexpr int right_shift = 11;
    static constexpr int left_shift = 3;
    uint64_t m_a;
    uint64_t m_b;
    uint64_t m_c;
    uint64_t m_counter;
};


int main()
{ __builtin_trap() /* STUB: not implemented */; }
