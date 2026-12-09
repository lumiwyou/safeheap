/**
 * @file test.c
 * @brief Unit Testing used by Github Actions
 *
 * Performs test scenarios on various functions of the library.
 *
 * @author
 * Lumi Hyväri <lumi.hyvari@gmail.com>
 *
 * @copyright
 * SPDX-License-Identifier: GPL-3.0-or-later
 */

#include <assert.h>
#include <stdio.h>
#include <time.h>
#include <safeheap.h>
#include <string.h>
#include <interface/allocate/allocate.h>

#define ANSI_COLOR_RED     "\x1b[31m"
#define ANSI_COLOR_GREEN   "\x1b[32m"
#define ANSI_COLOR_YELLOW  "\x1b[33m"
#define ANSI_COLOR_BLUE    "\x1b[34m"
#define ANSI_COLOR_MAGENTA "\x1b[35m"
#define ANSI_COLOR_CYAN    "\x1b[36m"
#define ANSI_COLOR_RESET   "\x1b[0m"

void log_message(const char * type, const char * text) {
    if (!text) {
        fprintf(stderr, "Invalid log message\n");
        return;
    }
    time_t now = time(NULL);
    char * output = ctime(&now);
    for(int c = 0; c < strlen(output); c++) {
        if(output[c] == '\n') {
            output[c] = ' ';
        }
    }
    
    char * color = ANSI_COLOR_RESET;
    if(strcmp("error", type)) {
        color = ANSI_COLOR_RED;
    }
    if(strcmp("info", type)) {
        color = ANSI_COLOR_RESET;
    }
    if(strcmp("success", type)) {
        color = ANSI_COLOR_GREEN;
    }
    
    printf("%s| %s %s %s: %s\n", output, color, type, ANSI_COLOR_RESET, text);
}

void start_test_log(const char * function_name) {
    char msg[strlen(function_name) + 1 + (strlen("*** ") * 2)];
    snprintf(msg, sizeof(msg), "*** %s ***", function_name);
    log_message("info", msg);
}

void TEST_PUBLIC_SFP_MALLOC(Sensitivity grade) {
    start_test_log(__func__);
    const char * test_string = "This is a string";
    SecureHandle my_string = sfp_malloc(sizeof(test_string), grade);
    sfp_free(my_string);
}

void TEST_PUBLIC_INTERFACES(Sensitivity grade) {
    start_test_log(__func__);
    TEST_PUBLIC_SFP_MALLOC(grade);
    ///TEST_PUBLIC_SFP_CALLOC(grade);
    ///TEST_PUBLIC_SFP_REALLOC(grade);
    ///TEST_PUBLIC_SFP_FREE(grade);
    //TEST_PUBLIC_SFP_WRITE(grade);
    //TEST_PUBLIC_SFP_READ(grade);
}

SecureHandle TEST_CREATE_SECURE_OBJECT(Sensitivity grade) {
    start_test_log(__func__);
    for(size_t sz = 0; sz < 1000; sz++) {
        SecureHandle secure_handle = create_secure_object(grade, sz);
        
        if(secure_handle == NULL) {
            log_message("error", "unable to create object");
        }
        
        SecureObjectContext * context = get_secure_object(secure_handle);
        
        if(context == NULL) {
            log_message("error", "get_secure_object returned NULL");
        }
        
        return secure_handle;
    }
}
void TEST_DELETE_SECURE_OBJECT(SecureHandle secure_handle) {
    start_test_log(__func__);
    delete_secure_object(secure_handle);
    if(get_secure_object(secure_handle) != NULL) {
        log_message("error", "get_secure_object returned else than NULL (failed)");
    }
}

void TEST_FRAGMENT_MALLOC(SecureHandle secure_handle) {
    start_test_log(__func__);
    SecureObjectContext * context = get_secure_object(secure_handle);
    int count = fragment_malloc(secure_handle, context->scheme);
    
    if(count <= 0) {
        log_message("error", "no fragments as return count indicated");
    }
    
    if(context->memory_unit_count != count) {
        log_message("error", "memory_unit_count not same as returned count");
    }
}

void TEST_INTERNALS(Sensitivity grade) {
    start_test_log(__func__);
    SecureHandle secure_handle = TEST_CREATE_SECURE_OBJECT(grade);
    TEST_FRAGMENT_MALLOC(secure_handle);
    TEST_DELETE_SECURE_OBJECT(secure_handle);
}

void TEST_GRADE(Sensitivity grade) {
    start_test_log(__func__);
    TEST_INTERNALS(grade);
    TEST_PUBLIC_INTERFACES(grade);
}

Sensitivity GRADES_TO_TEST[] = {
    CRITICAL,
    INTERNAL,
    PUBLIC
};

int main(void) {
    start_test_log(__func__);
    for(int g = 0; g < sizeof(GRADES_TO_TEST) / sizeof(Sensitivity); g++) {
        TEST_GRADE(GRADES_TO_TEST[g]);
    }
}