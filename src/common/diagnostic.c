#include "diagnostic.h"

const char *velo_diagnostic_code_str_long(velo_diagnostic_code_t code) {
    switch(code) {
        #define X(IDENT, CODE, STRING) case VELO_DIAG_CODE_##IDENT: return STRING;
        DIAGNOSTIC_CODES(X)
        #undef X
        default:
            return "unknown error";
    }
}

const char *velo_diagnostic_code_str_short(velo_diagnostic_code_t code) {
    switch(code) {
        #define X(IDENT, CODE, STRING) case VELO_DIAG_CODE_##IDENT: return #IDENT;
        DIAGNOSTIC_CODES(X)
        #undef X
        default:
            return "UNKNOWN";
    }
}
