#include <stdlib.h>
#include <errno.h>
#include <string.h>
#include "common/diagnostics/codes.h"
#include "common/diagnostics/log.h"
#include "common/text/str.h"
#include "file.h"

velo_file_t *velo_target_fopen(const char *filename, size_t filename_length, const char *dir, velo_fopen_type_t type, const velo_target_t *target) {
    char *str = NULL;
    velo_file_t *file = NULL;

    switch(type) {
        case VELO_FOPEN_TYPE_ROOT: {
            file = velo_fopenf_rb("%.*s", (int)filename_length, filename);
            break;
        }
        
        case VELO_FOPEN_TYPE_LOCAL: {
            
            //first try files that are in the same directory as itself
            file = velo_fopenf_rb("%s/%.*s", dir, (int)filename_length, filename);
            if(file) {
                break;
            }
            
            //then try to load it normally
            file = velo_fopenf_rb("%.*s", (int)filename_length, filename);
            if(file) {
                break;
            }
            //otherwise, fall through to the system include paths
        }
        case VELO_FOPEN_TYPE_SYSTEM: {
            file = velo_fopenf_rb("/usr/include/%.*s", (int)filename_length, filename);
            break;
        }
        default:
            goto err;
    }
    free(str);
    return file;
err:
    free(str);
    velo_fclose(file);
    return NULL;
}

velo_target_file_t velo_target_read_file(const char *filename, size_t filename_length, const char *dir, velo_fopen_type_t type, const velo_target_t *target, velo_mem_ctx_t *translation_unit_mem_ctx) {
    errno = 0;
    velo_target_file_t result = {0};
    velo_file_t *file = velo_target_fopen(filename, filename_length, dir, type, target);
    if(!file) {
        velo_log_err(VELO_DIAG_CODE_FILE_IO_ERROR, "unable to open '%.*s': %s", (int)filename_length, filename, strerror(errno));
        return result;
    }

    //read contents
    result.contents = velo_str_from_file(file, translation_unit_mem_ctx);
    if(!result.contents) {
        velo_log_err(VELO_DIAG_CODE_FILE_IO_ERROR, "unable to read content of file '%.*s'");
        goto err;
    }

    //copy path
    result.path = velo_mem_copy(translation_unit_mem_ctx, file->path, strlen(file->path) + 1);
    
    velo_fclose(file);
    return result;
err:
    velo_fclose(file);
    return result;
}
