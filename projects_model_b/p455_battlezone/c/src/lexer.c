#include "common.h"

int lex_split(char *line, char **tokens, int capacity) {
    int count = 0;
    char *cursor = line;
    while (*cursor != '\0' && count < capacity) {
        while (*cursor != '\0' && isspace((unsigned char)*cursor)) ++cursor;
        if (*cursor == '\0') break;
        tokens[count++] = cursor;
        while (*cursor != '\0' && !isspace((unsigned char)*cursor)) ++cursor;
        if (*cursor != '\0') *cursor++ = '\0';
    }
    return count;
}

const char *lex_arg(const LexArgs *args, const char *key) {
    for (int index = 0; index < args->count; ++index) {
        if (strcmp(args->keys[index], key) == 0) return args->values[index];
    }
    return NULL;
}

int lex_decode(char **tokens, int count, const char *const *allowed, int allowed_count,
               const char *const *required, int required_count, LexArgs *out, const char **error) {
    out->count = 0;
    *error = NULL;
    for (int index = 1; index < count; ++index) {
        char *equals = strchr(tokens[index], '=');
        if (equals == NULL) { *error = "BAD_SYNTAX"; return 0; }
        *equals = '\0';
        char *key = tokens[index], *value = equals + 1;
        for (char *ch = key; *ch; ++ch) *ch = (char)tolower((unsigned char)*ch);
        if (*key == '\0' || *value == '\0') { *error = "BAD_ARG"; return 0; }
        bool known = false;
        for (int slot = 0; slot < allowed_count; ++slot) {
            if (strcmp(key, allowed[slot]) == 0) { known = true; break; }
        }
        if (!known || lex_arg(out, key) != NULL) { *error = "BAD_ARG"; return 0; }
        out->keys[out->count] = key;
        out->values[out->count] = value;
        ++out->count;
    }
    for (int index = 0; index < required_count; ++index) {
        if (lex_arg(out, required[index]) == NULL) { *error = "BAD_ARG"; return 0; }
    }
    return 1;
}

int lex_parse_int(const char *text, int64_t low, int64_t high, int64_t *out) {
    if (text == NULL || *text == '\0') return 0;
    const char *cursor = text;
    bool negative = false;
    if (*cursor == '+' || *cursor == '-') { negative = *cursor == '-'; ++cursor; }
    if (*cursor == '\0') return 0;
    int64_t value = 0;
    while (*cursor != '\0') {
        if (!isdigit((unsigned char)*cursor)) return 0;
        int digit = *cursor - '0';
        if (value > (INT64_MAX - digit) / 10) return 0;
        value = value * 10 + digit;
        ++cursor;
    }
    if (negative) value = -value;
    if (value < low || value > high) return 0;
    *out = value;
    return 1;
}

int lex_parse_ident(const char *text, char *out, size_t capacity) {
    size_t length = text == NULL ? 0 : strlen(text);
    if (length == 0 || length > 32 || length >= capacity) return 0;
    for (size_t index = 0; index < length; ++index) {
        char ch = text[index];
        if (!isalnum((unsigned char)ch) && ch != '_' && ch != '-') return 0;
    }
    memcpy(out, text, length + 1);
    return 1;
}

int lex_parse_kind(const char *text, char *out, size_t capacity) {
    char lower[16];
    size_t length = text == NULL ? 0 : strlen(text);
    if (length == 0 || length >= sizeof(lower) || length >= capacity) return 0;
    for (size_t index = 0; index <= length; ++index) {
        lower[index] = (char)tolower((unsigned char)text[index]);
    }
    if (strcmp(lower, "light") != 0 && strcmp(lower, "medium") != 0 && strcmp(lower, "heavy") != 0) {
        return 0;
    }
    memcpy(out, lower, length + 1);
    return 1;
}

int lex_parse_bool(const char *text, bool *out) {
    if (text == NULL) return 0;
    if (strcmp(text, "true") == 0) { *out = true; return 1; }
    if (strcmp(text, "false") == 0) { *out = false; return 1; }
    return 0;
}
