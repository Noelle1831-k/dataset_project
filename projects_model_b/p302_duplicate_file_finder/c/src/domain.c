#include "common.h"

static bool text_ok(const char *text, const char *allowed, size_t lo, size_t hi) {
    size_t i;
    size_t len;
    if (text == NULL) return false;
    len = strlen(text);
    if (len < lo || len > hi) return false;
    for (i = 0; i < len; ++i) if (strchr(allowed, text[i]) == NULL) return false;
    return true;
}

StatusCode dom_valid_id(const char *text) {
    static const char *chars = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_-";
    return text_ok(text, chars, 1, 16) ? ST_OK : ST_BAD_ARG;
}

StatusCode dom_valid_name(const char *text) {
    static const char *chars = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789._-";
    return text_ok(text, chars, 1, 32) ? ST_OK : ST_BAD_ARG;
}

StatusCode dom_valid_path(const char *text) {
    static const char *chars = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789._-/";
    if (text == NULL || text[0] != '/' || strstr(text, "//") != NULL) return ST_BAD_ARG;
    return text_ok(text, chars, 1, 80) ? ST_OK : ST_BAD_ARG;
}

StatusCode dom_valid_hash(const char *text) {
    static const char *chars = "0123456789abcdef";
    return text_ok(text, chars, 8, 8) ? ST_OK : ST_BAD_ARG;
}

StatusCode dom_create(const Parsed *parsed, FileRecord *out) {
    const char *id = lex_get(parsed, "id");
    const char *name = lex_get(parsed, "name");
    const char *size = lex_get(parsed, "size");
    const char *hash = lex_get(parsed, "hash");
    const char *path = lex_get(parsed, "path");
    int64_t value;
    StatusCode status;
    if (id == NULL || name == NULL || size == NULL || hash == NULL) return ST_BAD_ARG;
    if (dom_valid_id(id) != ST_OK || dom_valid_name(name) != ST_OK || dom_valid_hash(hash) != ST_OK) return ST_BAD_ARG;
    status = lex_parse_uint(size, 0, MAX_SIZE, &value);
    if (status != ST_OK) return status;
    if (path != NULL && dom_valid_path(path) != ST_OK) return ST_BAD_ARG;
    strcpy(out->id, id);
    strcpy(out->name, name);
    out->size = value;
    strcpy(out->hash, hash);
    if (path != NULL) strcpy(out->path, path);
    else { strcpy(out->path, "/"); strcat(out->path, name); }
    return ST_OK;
}

StatusCode dom_update(const FileRecord *current, const Parsed *parsed, FileRecord *out) {
    const char *name = lex_get(parsed, "name");
    const char *size = lex_get(parsed, "size");
    const char *hash = lex_get(parsed, "hash");
    const char *path = lex_get(parsed, "path");
    int64_t value;
    StatusCode status;
    *out = *current;
    if (name != NULL) { if (dom_valid_name(name) != ST_OK) return ST_BAD_ARG; strcpy(out->name, name); }
    if (size != NULL) {
        status = lex_parse_uint(size, 0, MAX_SIZE, &value);
        if (status != ST_OK) return status;
        out->size = value;
    }
    if (hash != NULL) { if (dom_valid_hash(hash) != ST_OK) return ST_BAD_ARG; strcpy(out->hash, hash); }
    if (path != NULL) { if (dom_valid_path(path) != ST_OK) return ST_BAD_ARG; strcpy(out->path, path); }
    return ST_OK;
}

void dom_format_file(const FileRecord *record, bool with_size, char *out, size_t cap) {
    if (with_size)
        snprintf(out, cap, "FILE id=%s name=%s size=%" PRId64 " hash=%s path=%s", record->id, record->name, record->size, record->hash, record->path);
    else
        snprintf(out, cap, "FILE id=%s name=%s path=%s", record->id, record->name, record->path);
}

int dom_cmp_name(const void *left, const void *right) {
    const FileRecord *a = (const FileRecord *)left;
    const FileRecord *b = (const FileRecord *)right;
    int order = strcmp(a->name, b->name);
    if (order != 0) return order;
    order = strcmp(a->path, b->path);
    if (order != 0) return order;
    return strcmp(a->id, b->id);
}
