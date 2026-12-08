#include "common.h"

static int is_ascii_space(char ch) {
    return ch == ' ' || ch == '\t' || ch == '\n' || ch == '\r';
}

static int copy_text(char *target, size_t capacity, const char *source, size_t length) {
    if (length >= capacity) {
        return 0;
    }
    memcpy(target, source, length);
    target[length] = '\0';
    return 1;
}

int lex_parse_line(const char *raw, ParsedLine *out) {
    const char *cursor = raw;
    memset(out, 0, sizeof(*out));
    while (*cursor != '\0' && is_ascii_space(*cursor)) {
        ++cursor;
    }
    if (*cursor == '\0') {
        return 0;
    }
    const char *start = cursor;
    while (*cursor != '\0' && !is_ascii_space(*cursor)) {
        ++cursor;
    }
    if (!copy_text(out->command, sizeof(out->command), start, (size_t)(cursor - start))) {
        out->error = 1;
        return 1;
    }
    for (size_t index = 0; out->command[index] != '\0'; ++index) {
        out->command[index] = (char)toupper((unsigned char)out->command[index]);
    }
    while (*cursor != '\0') {
        while (*cursor != '\0' && is_ascii_space(*cursor)) {
            ++cursor;
        }
        if (*cursor == '\0') {
            break;
        }
        start = cursor;
        while (*cursor != '\0' && !is_ascii_space(*cursor)) {
            ++cursor;
        }
        size_t token_len = (size_t)(cursor - start);
        const char *equals = memchr(start, '=', token_len);
        if (equals == NULL || equals == start || equals == start + token_len - 1 ||
            memchr(equals + 1, '=', (size_t)(start + token_len - equals - 1)) != NULL) {
            out->error = 1;
            continue;
        }
        size_t key_len = (size_t)(equals - start);
        size_t value_len = token_len - key_len - 1;
        if (out->nargs >= LEX_MAX_ARGS || key_len >= LEX_KEY_MAX || value_len >= LEX_VALUE_MAX) {
            out->error = 1;
            continue;
        }
        const char *key = start;
        int duplicate = 0;
        for (int index = 0; index < out->nargs; ++index) {
            if (strlen(out->keys[index]) == key_len &&
                memcmp(out->keys[index], key, key_len) == 0) {
                duplicate = 1;
                break;
            }
        }
        if (duplicate) {
            out->error = 1;
            continue;
        }
        copy_text(out->keys[out->nargs], LEX_KEY_MAX, key, key_len);
        copy_text(out->values[out->nargs], LEX_VALUE_MAX, equals + 1, value_len);
        out->nargs += 1;
    }
    return 1;
}

int lex_parse_i64(const char *text, int64_t *value) {
    if (text == NULL || text[0] == '\0') {
        return 0;
    }
    const char *cursor = text;
    int negative = 0;
    if (*cursor == '+' || *cursor == '-') {
        negative = *cursor == '-';
        ++cursor;
    }
    if (*cursor == '\0') {
        return 0;
    }
    int64_t parsed = 0;
    while (*cursor != '\0') {
        if (*cursor < '0' || *cursor > '9') {
            return 0;
        }
        int digit = *cursor - '0';
        if (parsed > (INT64_MAX - digit) / 10) {
            return 0;
        }
        parsed = parsed * 10 + digit;
        ++cursor;
    }
    *value = negative ? -parsed : parsed;
    return 1;
}

int lex_valid_id(const char *value) {
    size_t length = strlen(value);
    if (length == 0 || length > 16) {
        return 0;
    }
    for (size_t index = 0; index < length; ++index) {
        char ch = value[index];
        int alpha = (ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z');
        int digit = ch >= '0' && ch <= '9';
        if (!alpha && !digit && ch != '_') {
            return 0;
        }
    }
    return 1;
}

int lex_exact_keys(const ParsedLine *line, const char **keys, int count) {
    if (line->error || line->nargs != count) {
        return 0;
    }
    for (int index = 0; index < count; ++index) {
        if (lex_arg(line, keys[index]) == NULL) {
            return 0;
        }
    }
    return 1;
}

const char *lex_arg(const ParsedLine *line, const char *key) {
    for (int index = 0; index < line->nargs; ++index) {
        if (strcmp(line->keys[index], key) == 0) {
            return line->values[index];
        }
    }
    return NULL;
}
