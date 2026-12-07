#include "common.h"

static int dom_kind_valid(const char *kind) {
    if (kind == NULL) {
        return 0;
    }
    return strcmp(kind, "FILE") == 0 || strcmp(kind, "DIR") == 0;
}

int dom_build(const char *path, int64_t size, const char *kind, Entry *out) {
    if (!lex_path(path) || kind == NULL) {
        return 0;
    }
    if (size < 0 || size > MAX_SIZE) {
        return 0;
    }
    if (!dom_kind_valid(kind)) {
        return 0;
    }
    snprintf(out->path, PATH_CAP, "%s", path);
    out->size = size;
    snprintf(out->kind, sizeof(out->kind), "%s", kind);
    return 1;
}

int dom_alert(const Entry *entry) {
    return entry->size >= ALERT_BYTES;
}
