#include <stdint.h>

int32_t main() {

    uint32_t num = 012345678;
    num = 0123456789;
    num = 0uLl;
    num = 0ULl;
    num = 0uu;
    num = 0lll;
    num = 0q134;
    num = 0b10101; //binary numbers are not part of the C17 standard
    
    return 0;
}
