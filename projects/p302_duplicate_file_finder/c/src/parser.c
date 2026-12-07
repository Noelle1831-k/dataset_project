#include "app.h"

#include <ctype.h>
#include <errno.h>

size_t tokenize(char *line, char **tokens, size_t max_tokens) {
    size_t count = 0;
    char *cursor = line;
    while (*cursor != '\0') {
        while (*cursor != '\0' && isspace((unsigned char)*cursor)) {
            cursor++;
        }
        if (*cursor == '\0') {
            break;
        }
        if (count >= max_tokens) {
            break;
        }
        tokens[count] = cursor;
        count++;
        while (*cursor != '\0' && !isspace((unsigned char)*cursor)) {
            cursor++;
        }
        if (*cursor != '\0') {
            *cursor = '\0';
            cursor++;
        }
    }
    return count;
}

bool parse_long(const char *text, long long *value) {
    char *end = NULL;
    errno = 0;
    long long parsed = strtoll(text, &end, 10);
    if (end == text || *end != '\0' || errno == ERANGE) {
        return false;
    }
    *value = parsed;
    return true;
}

bool parse_id(const char *text, int *value) {
    long long parsed = 0;
    if (!parse_long(text, &parsed)) {
        return false;
    }
    if (parsed < 1 || parsed > MAX_ID) {
        return false;
    }
    *value = (int)parsed;
    return true;
}

bool parse_size(const char *text, long long *value) {
    long long parsed = 0;
    if (!parse_long(text, &parsed)) {
        return false;
    }
    if (parsed < 0 || parsed > MAX_SIZE) {
        return false;
    }
    *value = parsed;
    return true;
}

static bool copy_field(char *target, const char *source) {
    size_t length = strlen(source);
    if (length == 0 || length >= FIELD_CAP) {
        return false;
    }
    memcpy(target, source, length + 1);
    return true;
}

bool parse_record(char **args, size_t argc, FileItem *record) {
    if (argc != 5) {
        return false;
    }
    int id = 0;
    long long size = 0;
    if (!parse_id(args[0], &id) || !parse_size(args[2], &size)) {
        return false;
    }
    if (!copy_field(record->name, args[1]) || !copy_field(record->hash, args[3])) {
        return false;
    }
    if (!copy_field(record->dir, args[4])) {
        return false;
    }
    record->id = id;
    record->size = size;
    return true;
}

bool valid_kind(const char *kind) {
    return strcmp(kind, "content") == 0 || strcmp(kind, "name") == 0 || strcmp(kind, "size") == 0;
}
