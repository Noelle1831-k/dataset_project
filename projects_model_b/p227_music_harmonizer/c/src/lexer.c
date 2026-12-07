#include "common.h"

static bool copy_token(char *dest, size_t cap, const char *start, size_t length) {
    if (length >= cap) {
        return false;
    }
    memcpy(dest, start, length);
    dest[length] = '\0';
    return true;
}

void lex_parse_line(const char *line, Parsed *parsed) {
    memset(parsed, 0, sizeof(Parsed));
    const char *cursor = line;
    while (*cursor != '\0' && isspace((unsigned char)*cursor)) {
        ++cursor;
    }
    if (*cursor == '\0') {
        return;
    }
    const char *start = cursor;
    while (*cursor != '\0' && !isspace((unsigned char)*cursor)) {
        ++cursor;
    }
    if (!copy_token(parsed->command, sizeof(parsed->command), start,
                    (size_t)(cursor - start))) {
        parsed->error = "SYNTAX";
        return;
    }
    for (size_t i = 0; parsed->command[i] != '\0'; ++i) {
        char ch = (char)toupper((unsigned char)parsed->command[i]);
        if (ch < 'A' || ch > 'Z') {
            parsed->error = "SYNTAX";
            return;
        }
        parsed->command[i] = ch;
    }
    while (true) {
        while (*cursor != '\0' && isspace((unsigned char)*cursor)) {
            ++cursor;
        }
        if (*cursor == '\0') {
            break;
        }
        start = cursor;
        while (*cursor != '\0' && !isspace((unsigned char)*cursor)) {
            ++cursor;
        }
        const char *equals = memchr(start, '=', (size_t)(cursor - start));
        if (equals == NULL || equals == start || equals + 1 == cursor) {
            parsed->error = "SYNTAX";
            return;
        }
        const size_t key_length = (size_t)(equals - start);
        const size_t value_length = (size_t)(cursor - equals - 1);
        if (parsed->arg_count >= MAX_ARGS ||
            !copy_token(parsed->keys[parsed->arg_count], MAX_KEY_LEN + 1,
                        start, key_length) ||
            !copy_token(parsed->values[parsed->arg_count], MAX_VALUE_LEN + 1,
                        equals + 1, value_length)) {
            parsed->error = "SYNTAX";
            return;
        }
        for (int i = 0; i < parsed->arg_count; ++i) {
            if (strcmp(parsed->keys[i], parsed->keys[parsed->arg_count]) == 0) {
                parsed->error = "SYNTAX";
                return;
            }
        }
        ++parsed->arg_count;
    }
}

StatusCode lex_uint(const char *text, int64_t low, int64_t high, int64_t *out) {
    if (text == NULL || *text == '\0') {
        return ST_BAD_ARG;
    }
    int64_t value = 0;
    for (const char *p = text; *p != '\0'; ++p) {
        if (*p < '0' || *p > '9') {
            return ST_BAD_ARG;
        }
        value = value * 10 + (int64_t)(*p - '0');
        if (value > high) {
            return ST_BAD_ARG;
        }
    }
    if (value < low) {
        return ST_BAD_ARG;
    }
    *out = value;
    return ST_OK;
}

StatusCode lex_id(const char *text, char *out) {
    const size_t length = strlen(text);
    if (length == 0 || length > MAX_ID_LEN) {
        return ST_BAD_ARG;
    }
    for (const char *p = text; *p != '\0'; ++p) {
        const bool valid = (*p >= 'A' && *p <= 'Z') || (*p >= 'a' && *p <= 'z') ||
                           (*p >= '0' && *p <= '9') || *p == '_';
        if (!valid) {
            return ST_BAD_ARG;
        }
    }
    memcpy(out, text, length + 1);
    return ST_OK;
}

StatusCode lex_notes(const char *text, int64_t *out, int *count) {
    if (text == NULL || *text == '\0') {
        return ST_BAD_ARG;
    }
    int used = 0;
    const char *cursor = text;
    while (true) {
        const char *start = cursor;
        while (*cursor != '\0' && *cursor != ',') {
            ++cursor;
        }
        if (cursor == start || used >= MAX_NOTES) {
            return ST_BAD_ARG;
        }
        int64_t value = 0;
        for (const char *p = start; p < cursor; ++p) {
            if (*p < '0' || *p > '9') {
                return ST_BAD_ARG;
            }
            value = value * 10 + (int64_t)(*p - '0');
            if (value > 127) {
                return ST_BAD_ARG;
            }
        }
        out[used++] = value;
        if (*cursor == '\0') {
            break;
        }
        ++cursor;
        if (*cursor == '\0') {
            return ST_BAD_ARG;
        }
    }
    *count = used;
    return ST_OK;
}

const char *lex_check_args(const Parsed *parsed, const char *allowed[], size_t count) {
    for (int i = 0; i < parsed->arg_count; ++i) {
        bool known = false;
        for (size_t j = 0; j < count; ++j) {
            if (strcmp(parsed->keys[i], allowed[j]) == 0) {
                known = true;
                break;
            }
        }
        if (!known) {
            return "SYNTAX";
        }
    }
    return NULL;
}

bool lex_has_arg(const Parsed *parsed, const char *key) {
    return lex_get_arg(parsed, key) != NULL;
}

const char *lex_get_arg(const Parsed *parsed, const char *key) {
    for (int i = 0; i < parsed->arg_count; ++i) {
        if (strcmp(parsed->keys[i], key) == 0) {
            return parsed->values[i];
        }
    }
    return NULL;
}
