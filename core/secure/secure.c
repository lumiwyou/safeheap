#include "secure.h"

SecureObjectScheme security_schemes[3] = {
    {
        CRITICAL,
        {
            true, 
            0,  
        },
        {
            true,
            
        } 
    },
    {
        INTERNAL,
        {
            true,
            0
        }
    },
    {
        PUBLIC,
        {
            true,
            0
        }
    }
};

SecureObjectScheme * get_scheme_by_grade(Sensitivity grade) {
    for(int s = 0; s < (sizeof(security_schemes) / sizeof(SecureObjectScheme)); s++) {
        if(grade == security_schemes[s].sensitivity) {
            return &security_schemes[s];
        }
    }
    return NULL;
}