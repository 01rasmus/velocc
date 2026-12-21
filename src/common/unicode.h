#pragma once
#include <stddef.h>
#include <stdint.h>

typedef uint32_t velo_unicode_t;

typedef struct velo_unicode_code_range_t {
    velo_unicode_t start;
    velo_unicode_t end;
} velo_unicode_code_range_t;

extern const velo_unicode_code_range_t velo_unicode_range_ambiguous[];
extern const velo_unicode_code_range_t velo_unicode_range_full_width[];
extern const velo_unicode_code_range_t velo_unicode_range_wide[];
extern const velo_unicode_code_range_t velo_unicode_range_zero_width[];
extern const velo_unicode_code_range_t velo_unicode_range_control[];

size_t velo_unicode_decode(const char *str, velo_unicode_t *out_unicode);
size_t velo_unicode_byte_width(const char *str);
int32_t velo_unicode_is_valid_indent(velo_unicode_t unicode, int32_t initial, size_t original_bytes);
int32_t velo_unicode_is_inside_range(uint32_t unicode, const velo_unicode_code_range_t *ranges, size_t n);

/**
  * estimates the terminal width of a unicode code point.
  * the ambiguous code points are treated as 1 in width.
  * it does not consider graphemes or terminal specifics.
  *
  * the purpose of this function is to be a portable alternative to
  * POSIX's wcwidth. but they might not produce the same results.
  *
  * returns 0 for NUL  
  * returns -1 on control characters  
  * returns 0 for zero width characters (see velo_unicode_zero_range)  
  * returns 2 for wide characters (see velo_unicode_range_full_width and velo_unicode_range_wide)  
  * returns 1 for any other characters
  */
int32_t velo_unicode_display_width(velo_unicode_t unicode);
