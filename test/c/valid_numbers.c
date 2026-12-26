#include <stdint.h>

int32_t main() {

    int64_t octal = 01234567;
    octal = 01234567u;
    octal = 01234567ul;
    octal = 01234567ull;
    octal = 01234567l;
    octal = 01234567ll;
    octal = 01234567U;
    octal = 01234567UL;
    octal = 01234567ULL;
    octal = 01234567L;
    octal = 01234567LL;
    octal = 01234567LL;
    octal = 01234567uLL;
    octal = 01234567ULL;

    uint64_t dec = 123456789;
    dec = 123456789u;
    dec = 123456789ul;
    dec = 123456789ull;
    dec = 123456789l;
    dec = 123456789ll;
    dec = 123456789LL;
    dec = 123456789L;
    dec = 123456789UL;
    dec = 123456789ULL;
    dec = 123456789Ul;
    dec = 123456789Ull;
    dec = 123456789uL;
    dec = 123456789uLL;
    
    uint64_t hex = 0x0123456789;
    hex = 0xabcdef;
    hex = 0xABCDEF;
    hex = 0x0A1Bc3Ffe;
    hex = 0xabcdefllu;
    hex = 0xABCDEFLLU;
    hex = 0x0A1Bc3FfeLLu;
    hex = 0x0A1Bc3FfeLu;
    hex = 0x0A1Bc3Ffelu;
    hex = 0x0A1Bc3Ffellu;
    hex = 0x0A1Bc3FfellU;
    hex = 0x0A1Bc3FfelU;
    hex = 0x0A1Bc3FfeLU;
    hex = 0x0A1Bc3FfeLLU;
    hex = 0X1;

    return 0;
}
