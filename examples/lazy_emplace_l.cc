// ------------------------
// Windows specific example 
// curtesy of @kanonka
// ------------------------
#include <windows.h>
#include "parallel_hashmap/phmap.h"
#include <cstring>
#include <vector>
#include <ppl.h>

using Map =  phmap::parallel_flat_hash_map<std::string, int, phmap::priv::hash_default_hash<std::string>,
                                           phmap::priv::hash_default_eq<std::string>,
                                           std::allocator<std::pair<const std::string, int>>, 8, phmap::srwlock>;

class Dict
{
    Map m_stringsMap;

public:
    int addParallel(std::string&& str, volatile long* curIdx)
    { __builtin_trap() /* STUB: not implemented */; }
};

int main()
{ __builtin_trap() /* STUB: not implemented */; }
