#include "fragmentation.h"

int calculate_fragmentation(size_t size, size_t frag_size, int size_incremental_difference) {
    return size + size_incremental_difference / frag_size;
}