// example graciously provided @samuelpmish
// ----------------------------------------
//
// Getting rid of the mutexes for read access
//
// This example demonstrated how to populate a parallel_flat_hash_map from multiple
// concurrent threads (The map is protected by internal mutexes), but then doing a
// swap to get rid of the mutexes (and all locking) for accessing the same hash_map
// in `read` only mode, again concurrently from multiple threads.
// --------------------------------------------------------------------------------
#include <random>
#include <iostream>
#include <unordered_map>
#include <unordered_set>
#include "parallel_hashmap/phmap.h"

///////////////////////////////////////////////////////////////////////////////

#include <chrono>

class timer {
    typedef std::chrono::high_resolution_clock::time_point time_point;
    typedef std::chrono::duration<double>                  duration_type;

public:
    void   start()   { __builtin_trap() /* STUB: not implemented */; }
    void   stop()    { __builtin_trap() /* STUB: not implemented */; }
    double elapsed() { __builtin_trap() /* STUB: not implemented */; }

private:
    time_point then, now;
};  
  
///////////////////////////////////////////////////////////////////////////////

#include <thread>

struct threadpool {

    std::vector< uint64_t > partition(uint64_t n) { __builtin_trap() /* STUB: not implemented */; }

    threadpool(int n) : num_threads(n) { __builtin_trap() /* STUB: not implemented */; }

    template < typename lambda >
    void parallel_for(uint64_t n, const lambda & f) { __builtin_trap() /* STUB: not implemented */; }

    int num_threads;
    std::vector< std::thread > threads;
};
 
///////////////////////////////////////////////////////////////////////////////
 
template < int n >
using pmap = phmap::parallel_flat_hash_map< 
                uint64_t, 
                uint64_t,
                std::hash<uint64_t>,
                std::equal_to<uint64_t>, 
                std::allocator<std::pair<const uint64_t, uint64_t>>, 
                n, 
                std::mutex >;

template < int n >
using pmap_nullmutex = phmap::parallel_flat_hash_map< 
                uint64_t, 
                uint64_t,
                std::hash<uint64_t>,
                std::equal_to<uint64_t>, 
                std::allocator<std::pair<const uint64_t, uint64_t>>, 
                n, 
                phmap::NullMutex >;



template < typename Map, typename Map_nomutex >
void renumber(const std::vector< uint64_t > & vertex_ids, 
              std::vector< std::array< uint64_t, 4 > > elements,
              int num_threads) { __builtin_trap() /* STUB: not implemented */; }

int main() { __builtin_trap() /* STUB: not implemented */; }