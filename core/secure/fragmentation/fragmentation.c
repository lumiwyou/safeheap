#include "fragmentation.h"

int calculate_fragmentation(size_t total_size, size_t frag_size, size_t size_incremental_difference) {
    return total_size + size_incremental_difference / frag_size;
}