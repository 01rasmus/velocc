#include <stdio.h>
#include "common/diagnostics/codes.h"
#include "common/diagnostics/log.h"
#include "rawr.h"

#if defined(__WIN32)
    #include <windows.h>
    #include <io.h>
    #define velo_delay(MS)      Sleep((MS))
    #define velo_isatty(FD)     _isatty((FD))
    #define velo_fileno(F)      _fileno((F))
#elif defined(__unix__)
    #include <unistd.h>
    #define velo_delay(MS)      usleep((MS) * 1000)
    #define velo_isatty(FD)     isatty((FD))
    #define velo_fileno(F)      fileno((F))
#else
    #define velo_delay(MS)
    #define velo_isatty(FD)     0
    #define velo_fileno(F)      0
#endif

static const char *rawr_c = "#include <stdio.h>\n\nint main(void) {\n\tprintf(\"rawr! 🦖\\n\");\n\treturn 0;\n}\n";
static const char *rawr_bf = "++++++++++[>+++++++++++<-]>++++.\n-----------------.\n++++++++++++++++++++++.\n-----.\n>+++++++++++++++++++++++++++++++++.\n-.\n>----------------.\n>++++++++++[>++++++++++++++++<-]>-.\n+++++++.\n----------------.\n>++++++++++.\n";

static inline void print_hatched(const char *langauge) {
    velo_log_rawr(VELO_DIAG_CODE_RAWR_HATCHED, "a new '%s' program has hatched! 🦖", langauge);
}

int32_t velo_rawr(const char *type) {

    if(strcmp(type, "c") == 0) {
        print_hatched("c");
        if(!fputs(rawr_c, stdout)) {
            return 0;
        }
    } else if(strcmp(type, "bf") == 0) {
        print_hatched("bf");
        if(!fputs(rawr_bf, stdout)) {
            return 0;
        }
    } else {
        velo_log_rawr(VELO_DIAG_CODE_UNKNOWN_RAWR_LANGUAGE, "velocc could not hatch a new '%s' program because she doesn't know that language :( 🦖", type);
        return 0;
    }

    return 1;
}

int32_t velo_print_velo(uint16_t line_delay_ms, FILE *f) {
    int32_t res = 1;
    int32_t do_delay = velo_isatty(velo_fileno(f));
    for(size_t i = 0; i < sizeof(velo_ascii_art) / sizeof(*velo_ascii_art); i++) {
        if(do_delay && i != 0 && line_delay_ms > 0) {
            velo_delay(line_delay_ms);
        }
        res = res && (fputs(velo_ascii_art[i], f) != EOF);
        res = res && (fflush(f) != EOF);
    }
    return res;
}
