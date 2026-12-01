#include <stdlib.h>
#include <stdio.h>
#include <errno.h>
#include <string.h>
#include "str.h"

char* velo_str_from_file(const char* path, const char** out_err) {
    errno = 0;
    FILE* file = NULL;
    char* content = NULL;

    file = fopen(path, "rb");
    if(!file) {
        goto err;
    }

    fseek(file, 0, SEEK_END);
    size_t length = ftell(file) + 1;
    fseek(file, 0, SEEK_SET);
    content = malloc(length);
    if(!content) {
        goto err;
    }
    fread(content, 1, length, file);
    fclose(file);
    content[length - 1] = '\0';
    return content;
err:
    if(file) {
        fclose(file);
    }
    free(content);

    if(out_err && errno) {
        *out_err = strerror(errno);
    }
    return NULL;
}