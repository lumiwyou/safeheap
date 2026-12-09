#include "fragmentation.h"
#include "../../../core/memory/memory.h"

int calculate_fragmentation(size_t total_size, size_t frag_size, size_t size_incremental_difference) {
    return total_size + size_incremental_difference / frag_size;
}

int fragment_malloc(size_t total_size, SecureHandle secure_handle, SecureObjectScheme * scheme) {
    // Calculate fragment count from frag_size
    // Account for padding by certain encryption schemes
    size_t size = scheme->fragmentation.frag_size;
    int count = calculate_fragmentation(total_size, size, scheme->encryption.size_incremental_difference);
    
    // Allocate each fragment and add to memory unit list
    for(int x = 0; x < count; x++) {
        void * unit_address = malloc(size);
        add_memory_unit(secure_handle, unit_address, size);
    }
    
    return count;
}