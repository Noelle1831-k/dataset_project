#include "common.h"

bool lex_is_track_id(const char *value) {
    size_t len = 0;
    if (value == NULL || value[0] == '\0') {
        return false;
    }
    if (!isalpha((unsigned char)value[0])) {
        return false;
    }
    for (len = 1; value[len] != '\0'; ++len) {
        unsigned char ch = (unsigned char)value[len];
        if (!(isalnum(ch) || ch == '_' || ch == '-')) {
            return false;
        }
        if (len >= 16) {
            return false;
        }
    }
    return true;
}

bool lex_parse_int(const char *text, int64_t low, int64_t high, int64_t *out,
                   StatusCode *status) {
    int64_t value = 0;
    const char *cursor = text;
    if (text == NULL || text[0] == '\0') {
        *status = ST_BAD_ARG;
        return false;
    }
    while (*cursor != '\0') {
        if (!isdigit((unsigned char)*cursor)) {
            *status = ST_BAD_ARG;
            return false;
        }
        if (value > 100000) {
            *status = ST_BAD_ARG;
            return false;
        }
        value = value * 10 + (int64_t)(*cursor - '0');
        ++cursor;
    }
    if (value < low || value > high) {
        *status = ST_BAD_ARG;
        return false;
    }
    *out = value;
    return true;
}

int lex_split(char *line, char **tokens, int capacity) {
    int count = 0;
    char *cursor = line;
    while (*cursor != '\0') {
        while (*cursor != '\0' && isspace((unsigned char)*cursor)) {
            ++cursor;
        }
        if (*cursor == '\0') {
            break;
        }
        if (count < capacity) {
            tokens[count] = cursor;
        }
        ++count;
        while (*cursor != '\0' && !isspace((unsigned char)*cursor)) {
            ++cursor;
        }
        if (*cursor != '\0') {
            *cursor = '\0';
            ++cursor;
        }
    }
    if (count > capacity) {
        return capacity;
    }
    return count;
}

static int find_name(const char *const *names, int count, const char *key) {
    int index = 0;
    for (index = 0; index < count; ++index) {
        if (strcmp(names[index], key) == 0) {
            return index;
        }
    }
    return -1;
}

bool lex_decode(char **tokens, int count, const char *const *allowed, int allowed_count,
                const char *const *required, int required_count, Args *out,
                StatusCode *status) {
    int index = 0;
    out->count = 0;
    for (index = 0; index < count; ++index) {
        char *equals = strchr(tokens[index], '=');
        char *value = NULL;
        size_t key_len = 0;
        size_t value_len = 0;
        if (equals == NULL || equals == tokens[index]) {
            *status = ST_SYNTAX;
            return false;
        }
        value = equals + 1;
        if (value[0] == '\0' || strchr(value, '=') != NULL) {
            *status = ST_SYNTAX;
            return false;
        }
        *equals = '\0';
        if (find_name(allowed, allowed_count, tokens[index]) < 0) {
            *status = ST_SYNTAX;
            return false;
        }
        if (lex_arg(out, tokens[index]) != NULL) {
            *status = ST_SYNTAX;
            return false;
        }
        key_len = strlen(tokens[index]);
        value_len = strlen(value);
        if (key_len >= MAX_VALUE || value_len >= MAX_VALUE || out->count >= MAX_ARGS) {
            *status = ST_SYNTAX;
            return false;
        }
        strncpy(out->keys[out->count], tokens[index], MAX_VALUE - 1);
        out->keys[out->count][MAX_VALUE - 1] = '\0';
        strncpy(out->values[out->count], value, MAX_VALUE - 1);
        out->values[out->count][MAX_VALUE - 1] = '\0';
        out->count += 1;
    }
    for (index = 0; index < required_count; ++index) {
        if (lex_arg(out, required[index]) == NULL) {
            *status = ST_BAD_ARG;
            return false;
        }
    }
    return true;
}

const char *lex_arg(const Args *args, const char *key) {
    int index = 0;
    for (index = 0; index < args->count; ++index) {
        if (strcmp(args->keys[index], key) == 0) {
            return args->values[index];
        }
    }
    return NULL;
}
