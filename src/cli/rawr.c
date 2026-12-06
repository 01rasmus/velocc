#include "common/log.h"
#include "rawr.h"

static const char *rawr_c = "#include <stdio.h>\n\nint main(void) {\n\tprintf(\"rawr! 🦖\\n\");\n\treturn 0;\n}\n";
static const char *rawr_bf = "++++++++++[>+++++++++++<-]>++++.\n-----------------.\n++++++++++++++++++++++.\n-----.\n>+++++++++++++++++++++++++++++++++.\n-.\n>----------------.\n>++++++++++[>++++++++++++++++<-]>-.\n+++++++.\n----------------.\n>++++++++++.\n";

static inline void print_hatched(const char *langauge) {
    velo_log(VELO_BOLD VELO_GREEN "rawr: " VELO_RESET "a new '%s' program has hatched! 🦖\n", langauge);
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
        velo_log_err(VELO_BOLD VELO_GREEN "rawr: " VELO_RESET "velocc could not hatch a new '%s' program because she doesn't know that language :( 🦖\n", type);
        return 0;
    }

    return 1;
}