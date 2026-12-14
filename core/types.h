/**
 * @file types.h
 * @brief Internal data types and structure definitions
 *
 * Provides definitions of types and structures
 *
 * @author
 * Lumi Hyväri <lumi.hyvari@gmail.com>
 *
 * @copyright
 * SPDX-License-Identifier: GPL-3.0-or-later
 */

#pragma once

#include <stddef.h>

/// @brief The bridging handle between the user-space and the library internals.
typedef void * SecureHandle;

/// @brief A label that determines how sensitive the memory object is to unauthorized information disclosure.
typedef enum {
    CRITICAL,
    INTERNAL,
    PUBLIC,
    /// @brief Used to indicate pre-existing grade
    _DEFAULT
} Sensitivity;