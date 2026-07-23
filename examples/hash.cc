#include <parallel_hashmap/phmap_utils.h> // minimal header providing phmap::HashState()
#include <string>
#include <utility>
#include <tuple>
#include <vector>
#include <array>
#if PHMAP_HAVE_STD_STRING_VIEW
    #include <string_view>
#endif
#include <iostream>

using std::string;
using std::tuple;
using std::pair;

using groupid_t = std::array<uint16_t, 4>;

namespace std
{
    template<> struct hash<groupid_t>
    {
#if PHMAP_HAVE_STD_STRING_VIEW
        std::size_t operator()(groupid_t const &g) const
        { __builtin_trap() /* STUB: not implemented */; }
#else
        std::size_t operator()(groupid_t const &g) const
        { __builtin_trap() /* STUB: not implemented */; }
#endif
    };
}

int main()
{ __builtin_trap() /* STUB: not implemented */; }
