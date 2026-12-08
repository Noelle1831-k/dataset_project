#include "common.h"

static bool ascii_letter(char value) {
    return (value >= 'A' && value <= 'Z') || (value >= 'a' && value <= 'z');
}

static bool ascii_digit(char value) {
    return value >= '0' && value <= '9';
}

bool lex_is_team(const char *text) {
    size_t length = strlen(text);
    if (length < 1 || length >= TEAM_NAME_CAP) {
        return false;
    }
    if (!ascii_letter(text[0]) && !ascii_digit(text[0])) {
        return false;
    }
    for (size_t index = 1; index < length; ++index) {
        char value = text[index];
        if (!ascii_letter(value) && !ascii_digit(value) && value != '_' && value != '-') {
            return false;
        }
    }
    return true;
}

bool lex_parse_int(const char *text, int64_t low, int64_t high, int64_t *out) {
    const char *body = text;
    if (*body == '+' || *body == '-') {
        body += 1;
    }
    size_t digits = strlen(body);
    if (digits == 0 || digits > 12) {
        return false;
    }
    for (size_t index = 0; index < digits; ++index) {
        if (!ascii_digit(body[index])) {
            return false;
        }
    }
    int64_t value = strtoll(text, NULL, 10);
    if (value < low || value > high) {
        return false;
    }
    *out = value;
    return true;
}

const char *args_get(const Args *args, const char *key) {
    for (int index = 0; index < args->count; ++index) {
        if (strcmp(args->items[index].key, key) == 0) {
            return args->items[index].value;
        }
    }
    return NULL;
}

bool args_shape(const Args *args, const char *const required[], size_t count) {
    if ((size_t)args->count != count) {
        return false;
    }
    for (size_t index = 0; index < count; ++index) {
        const char *value = args_get(args, required[index]);
        if (value == NULL || value[0] == '\0') {
            return false;
        }
    }
    return true;
}

static bool copy_bounded(char *dest, size_t cap, const char *source, size_t length) {
    if (length == 0 || length >= cap) {
        return false;
    }
    memcpy(dest, source, length);
    dest[length] = '\0';
    return true;
}

bool lex_line(const char *line, LexResult *out) {
    out->command[0] = '\0';
    out->args.count = 0;
    out->syntax_error = false;
    const char *cursor = line;
    while (*cursor != '\0' && isspace((unsigned char)*cursor)) {
        ++cursor;
    }
    const char *start = cursor;
    while (*cursor != '\0' && !isspace((unsigned char)*cursor)) {
        ++cursor;
    }
    size_t command_len = (size_t)(cursor - start);
    if (command_len == 0 || command_len >= KEY_CAP) {
        out->syntax_error = true;
        return false;
    }
    for (size_t index = 0; index < command_len; ++index) {
        char value = (char)toupper((unsigned char)start[index]);
        if (!ascii_letter(value)) {
            out->syntax_error = true;
            return false;
        }
        out->command[index] = value;
    }
    out->command[command_len] = '\0';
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
        size_t token_len = (size_t)(cursor - start);
        const char *equals = memchr(start, '=', token_len);
        if (equals == NULL ||
            memchr(equals + 1, '=', (size_t)(cursor - equals - 1)) != NULL) {
            out->syntax_error = true;
            return false;
        }
        size_t key_len = (size_t)(equals - start);
        size_t value_len = token_len - key_len - 1;
        if (key_len == 0 || key_len >= KEY_CAP || value_len == 0 || value_len >= VALUE_CAP) {
            out->syntax_error = true;
            return false;
        }
        if (out->args.count >= MAX_ARGS) {
            out->syntax_error = true;
            return false;
        }
        ArgPair *pair = &out->args.items[out->args.count];
        for (size_t index = 0; index < key_len; ++index) {
            pair->key[index] = (char)tolower((unsigned char)start[index]);
        }
        pair->key[key_len] = '\0';
        for (size_t index = 0; index < key_len; ++index) {
            if (pair->key[index] != '_' && !ascii_letter(pair->key[index])) {
                out->syntax_error = true;
                return false;
            }
        }
        if (!copy_bounded(pair->value, VALUE_CAP, equals + 1, value_len)) {
            out->syntax_error = true;
            return false;
        }
        for (int index = 0; index < out->args.count; ++index) {
            if (strcmp(out->args.items[index].key, pair->key) == 0) {
                out->syntax_error = true;
                return false;
            }
        }
        out->args.count += 1;
    }
    return true;
}
