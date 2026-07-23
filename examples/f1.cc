/*
 * Make sure that the phmap.h header builds fine when included in two separate 
 * source files
 */
#include <string>
#include <parallel_hashmap/phmap.h>

using phmap::flat_hash_map;
 
int main()
{ __builtin_trap() /* STUB: not implemented */; }
