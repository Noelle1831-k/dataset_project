#include "common.h"

static void copy_lower(char *target, size_t capacity, const char *source) {
    size_t index = 0;
    while (source[index] != '\0' && index + 1 < capacity) {
        target[index] = (char)tolower((unsigned char)source[index]);
        index += 1;
    }
    target[index] = '\0';
}

StatusCode lex_parse(const char *raw, ParsedLine *out) {
    char work[512];
    char *cursor;
    bool first = true;
    memset(out, 0, sizeof(*out));
    if (strlen(raw) >= sizeof(work)) {
        return ST_SYNTAX;
    }
    snprintf(work, sizeof(work), "%s", raw);
    cursor = work;
    while (*cursor != '\0') {
        char *start;
        char *equals;
        while (*cursor != '\0' && isspace((unsigned char)*cursor)) {
            cursor += 1;
        }
        if (*cursor == '\0') {
            break;
        }
        start = cursor;
        while (*cursor != '\0' && !isspace((unsigned char)*cursor)) {
            cursor += 1;
        }
        if (*cursor != '\0') {
            *cursor = '\0';
            cursor += 1;
        }
        if (first) {
            size_t index = 0;
            while (start[index] != '\0' && index + 1 < sizeof(out->command)) {
                out->command[index] = (char)toupper((unsigned char)start[index]);
                index += 1;
            }
            out->command[index] = '\0';
            first = false;
            continue;
        }
        equals = strchr(start, '=');
        if (equals == NULL || equals == start || equals[1] == '\0') {
            return ST_SYNTAX;
        }
        *equals = '\0';
        if (out->count >= (size_t)MAX_FIELDS ||
            strlen(start) >= (size_t)MAX_FIELD ||
            strlen(equals + 1) >= (size_t)MAX_VALUE_TEXT) {
            return ST_BAD_ARG;
        }
        copy_lower(out->keys[out->count], MAX_FIELD, start);
        snprintf(out->values[out->count], MAX_VALUE_TEXT, "%s", equals + 1);
        out->count += 1;
    }
    return ST_OK;
}

const char *lex_get(const ParsedLine *line, const char *key) {
    size_t index;
    for (index = 0; index < line->count; ++index) {
        if (strcmp(line->keys[index], key) == 0) {
            return line->values[index];
        }
    }
    return NULL;
}

StatusCode lex_require(const ParsedLine *line, const char *allowed[],
                       const char *required[]) {
    size_t index;
    int slot;
    for (index = 0; index < line->count; ++index) {
        bool found = false;
        for (slot = 0; allowed[slot] != NULL; ++slot) {
            if (strcmp(line->keys[index], allowed[slot]) == 0) {
                found = true;
                break;
            }
        }
        if (!found) {
            return ST_BAD_ARG;
        }
    }
    for (slot = 0; required[slot] != NULL; ++slot) {
        if (lex_get(line, required[slot]) == NULL) {
            return ST_BAD_ARG;
        }
    }
    return ST_OK;
}

StatusCode lex_int(const char *text, int64_t low, int64_t high, int64_t *value) {
    size_t index = 0;
    char *end = NULL;
    long long parsed;
    if (text == NULL || text[0] == '\0') {
        return ST_BAD_ARG;
    }
    if (text[0] == '+' || text[0] == '-') {
        index = 1;
    }
    if (text[index] == '\0') {
        return ST_BAD_ARG;
    }
    while (text[index] != '\0') {
        if (!isdigit((unsigned char)text[index])) {
            return ST_BAD_ARG;
        }
        index += 1;
    }
    errno = 0;
    parsed = strtoll(text, &end, 10);
    if (end == NULL || *end != '\0') {
        return ST_BAD_ARG;
    }
    if (errno == ERANGE || parsed < low || parsed > high) {
        return ST_RANGE;
    }
    *value = (int64_t)parsed;
    return ST_OK;
}

StatusCode lex_value(const char *text, int64_t *value) {
    return lex_int(text, VALUE_MIN, VALUE_MAX, value);
}

StatusCode lex_horizon(const char *text, int *value) {
    int64_t parsed = 0;
    StatusCode status = lex_int(text, 1, HORIZON_MAX, &parsed);
    if (status == ST_OK) {
        *value = (int)parsed;
    }
    return status;
}

StatusCode lex_top(const char *text, int *value) {
    int64_t parsed = 0;
    StatusCode status = lex_int(text, 1, TOP_MAX, &parsed);
    if (status == ST_OK) {
        *value = (int)parsed;
    }
    return status;
}

StatusCode lex_steps(const char *text, int *value) {
    int64_t parsed = 0;
    StatusCode status = lex_int(text, 1, 4096, &parsed);
    if (status == ST_OK) {
        *value = (int)parsed;
    }
    return status;
}
