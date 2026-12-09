#include "allocate.h"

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

SecureHandle sfp_malloc(size_t size, Sensitivity grade) {
    SecureHandle secure_handle = create_secure_object(grade, size);
    SecureObjectContext * context = get_secure_object(secure_handle);
    SecureObjectScheme * scheme = context->scheme;

    if(scheme->fragmentation.enabled) { 
        fragment_malloc(size, secure_handle, scheme);
    }

    return secure_handle;
}

SecureHandle sfp_calloc(int num, size_t size, Sensitivity grade) {
    SecureHandle secure_handle = create_secure_object(grade, num * size);
    SecureObjectContext * context = get_secure_object(secure_handle);
    SecureObjectScheme * scheme = context->scheme;

    if(scheme->fragmentation.enabled) {
        fragment_malloc(size, secure_handle, scheme);
    }

    return secure_handle;
}

SecureHandle sfp_realloc(SecureHandle secure_handle, size_t size) {
    update_secure_object(secure_handle, _DEFAULT, size);
    return secure_handle;
}

void sfp_free(SecureHandle secure_handle) {
    SecureObjectContext * context = get_secure_object(secure_handle);
    SecureObjectScheme * scheme = context->scheme;

    if(scheme->data_wiping.enabled) {
        for(int m = 0; m < context->memory_unit_count; m++) {
            MemoryUnit * unit = context->memory_units[m];
            overwrite_data(unit->address, unit->length, scheme->sensitivity);
            free(unit->address);
        }
    }

    for(int m = 0; m < context->memory_unit_count; m++) {
        MemoryUnit * unit = context->memory_units[m];
        free(unit);
    }

    delete_secure_object(secure_handle);
}