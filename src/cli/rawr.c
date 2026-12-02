#include "common/log.h"
#include "rawr.h"

int32_t velo_rawr() {
    velo_log(VELO_BOLD VELO_GREEN "rawr: " VELO_RESET "a new program has hatched!\n");
    if(!fputs("#include <stdio.h>\n\nint main(void) {\n\tprintf(\"rawr! 🦖\\n\");\n\treturn 0;\n}\n", stdout)) {
        return 0;
    }

    return 1;
}