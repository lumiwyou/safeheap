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

#include <stdio.h>
#include <time.h>
#include <string.h>

#include <safeheap.h>
#include <interface/allocate/allocate.h>

#include <CUnit/Basic.h>
#include <CUnit/CUnit.h>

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

Sensitivity GRADES_TO_TEST[] = {
    CRITICAL,
    INTERNAL,
    PUBLIC
};

void test_crud_secure_object() {
    for(int g = 0; g < sizeof(GRADES_TO_TEST) / sizeof(Sensitivity); g++) {
        for(size_t sz = 0; sz < 5; sz++) {
             // Created?
            SecureHandle secure_handle = create_secure_object(sz, GRADES_TO_TEST[g]);
            CU_ASSERT(secure_handle != NULL);
            
            // Read?
            SecureObjectContext * context = get_secure_object(secure_handle);
            CU_ASSERT(context != NULL);
            
            // Modify?
            
            // Delete
            delete_secure_object(secure_handle);
            SecureObjectContext * del_context = get_secure_object(secure_handle);
            CU_ASSERT(del_context == NULL);
        }
    }
}

int main() {
    CU_initialize_registry();
    CU_pSuite internals_suite = CU_add_suite("InternalsTest", 0, 0);
    //CU_pSuite public_suite = CU_add_suite("publicTest", 0, 0);
    
    CU_add_test(internals_suite, "", test_crud_secure_object);
    
    CU_basic_run_tests();
    CU_cleanup_registry();
    return 0;
}