/**
 * @file fragmentation.h
 * @brief Internal fragmentation security mechanism
 *
 * Provides functions and definitions for implementing fragmentation of secure memory objects.
 *
 * @author
 * Lumi Hyväri <lumi.hyvari@gmail.com>
 *
 * @copyright
 * SPDX-License-Identifier: GPL-3.0-or-later
 */

#pragma once
#include <stdlib.h>
#include <stdbool.h>
#include <../../types.h>

/// @brief Security sub-scheme for fragmenting memory objects.
typedef struct {
    /// @brief Indicates if feature scheme is enabled
    bool enabled;
    /// @brief Amount of fragments to produce
    size_t frag_size;
} FragmentationScheme;

#include "../secure.h"

/// @brief Utility used for calculating the total_size of each fragment and the remainder
/// @param total_size [in] The size of the memory object
/// @param frag_size [in] The size of each fragment (smaller => more fragments)
/// @param size_incremental_difference [in] Cryptographical padding to the output
/// @return The amount of fragments
int calculate_fragmentation(size_t total_size, size_t frag_size, size_t size_incremental_difference);

/// @brief Wrapper used by sfp_malloc on fragmentation-enabled memory allocations
/// @param secure_handle A handle to the secure object
/// @param scheme A scheme from the secure object context
/// @return Count of fragments generated
int fragment_malloc(size_t total_size, SecureHandle secure_handle, SecureObjectScheme * scheme);