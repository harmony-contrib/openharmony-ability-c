/* SPDX-License-Identifier: MIT OR Apache-2.0 */
#include "oh_ability_file_uri.h"
#include <filemanagement/file_uri/oh_file_uri.h>
#include <string.h>

int OHAbility_FileUri_FromPath(const char *path, unsigned int length, char **uri) {
    if (!uri)
        return 401;
    *uri = NULL;
    if (!path || !length || path[0] != '/' || memchr(path, 0, length))
        return 401;
    return OH_FileUri_GetUriFromPath(path, length, uri);
}

int OHAbility_FileUri_ToPath(const char *uri, unsigned int length, char **path) {
    if (!path)
        return 401;
    *path = NULL;
    if (!uri || !length || memchr(uri, 0, length))
        return 401;
    return OH_FileUri_GetPathFromUri(uri, length, path);
}
