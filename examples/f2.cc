/*
 * Make sure that the phmap.h header builds fine when included in two separate 
 * source files
 */
#include <iostream>
#include <string>
#include <parallel_hashmap/phmap.h>

using phmap::flat_hash_map;
using Map = flat_hash_map<std::string, std::string>;

void f2(Map& email)
{ __builtin_trap() /* STUB: not implemented */; }
