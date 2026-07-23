/*
 *
 * Example of dumping a map, containing values which are phmap maps or sets
 * building this requires c++17 support
 *
 */

#include <iostream>
#include <parallel_hashmap/phmap_dump.h>

template <class K, class V>
class MyMap : public phmap::flat_hash_map<K, phmap::flat_hash_set<V>>
{
public:
    using Set = phmap::flat_hash_set<V>;

    void dump(const std::string &filename) 
    { __builtin_trap() /* STUB: not implemented */; }

    void load(const std::string & filename) 
    { __builtin_trap() /* STUB: not implemented */; }

    void insert(K k, V v) 
    { __builtin_trap() /* STUB: not implemented */; }

    friend std::ostream& operator<<(std::ostream& os, const MyMap& map)
    { __builtin_trap() /* STUB: not implemented */; }
};

int main()
{ __builtin_trap() /* STUB: not implemented */; }
