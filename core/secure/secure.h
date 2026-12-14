/**
 * @file secure.h
 * @brief Internal security scheme and sensitivity management
 *
 * Provides functions and definitions for secure schemes and sensitivity classes.
 *
 * @author
 * Lumi Hyväri <lumi.hyvari@gmail.com>
 *
 * @copyright
 * SPDX-License-Identifier: GPL-3.0-or-later
 */

#pragma once
#include <stdbool.h>
#include <stdlib.h>
#include "encryption/encryption.h"
#include "fragmentation/fragmentation.h"
#include "noising/noising.h"

#include "wiping/wiping.h"

/// @brief The security scheme for which to use for securing memory objects.
/// Contains sub-schemes such as encryption, fragmentation, noising, data wiping, etc.
typedef struct
{
    Sensitivity sensitivity;
    EncryptionScheme encryption;
    FragmentationScheme fragmentation;
    NoisingScheme noising;
    DataWipingScheme data_wiping;
} SecureObjectScheme;

/// @brief A list of the available schemes to use
extern SecureObjectScheme security_schemes [3];

/// @brief Retrieves security scheme by grade attribute
/// @param grade Grade to match against
/// @param size (Optional) Size of the memory object
/// @return Security scheme pointer
SecureObjectScheme * get_scheme_by_grade(Sensitivity grade);