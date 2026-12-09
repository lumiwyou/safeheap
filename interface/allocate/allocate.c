#include "allocate.h"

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