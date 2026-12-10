#pragma once
/**
 * @file assert.h
 * @brief Checks for the unit tests.
 */

#include <stdio.h>
#include <stdlib.h>

/**
 * @brief Stop the test with its file, line and the failed condition if `condition` is false.
 *
 * Wrapped in do { ... } while (0) so it acts like one statement, even after an unbraced if.
 */
#define TEST_ASSERT(condition)                                                                     \
    do {                                                                                           \
        if (!(condition)) {                                                                        \
            fprintf(stderr, "%s:%d: failed: %s\n", __FILE__, __LINE__, #condition);                \
            exit(1);                                                                               \
        }                                                                                          \
    } while (0)
