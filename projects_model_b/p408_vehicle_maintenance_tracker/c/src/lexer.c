#include "common.h"

static bool is_ascii_letter(char ch) {
    return (ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z');
}

static bool is_ascii_digit(char ch) {
    return ch >= '0' && ch <= '9';
}

static bool valid_command(const char *text) {
    size_t length = strlen(text);
    if (length == 0 || length >= CMD_LEN) {
        return false;
    }
    for (size_t index = 0; index < length; ++index) {
        if (text[index] < 'A' || text[index] > 'Z') {
            return false;
        }
    }
    return true;
}

static bool valid_key(const char *text) {
    size_t length = strlen(text);
    if (length == 0 || length >= KEY_LEN) {
        return false;
    }
    for (size_t index = 0; index < length; ++index) {
        char ch = text[index];
        if (!(is_ascii_letter(ch) || is_ascii_digit(ch) || ch == '_')) {
            return false;
        }
    }
    return true;
}

StatusCode lex_parse_line(char *line, Parsed *parsed) {
    parsed->command[0] = '\0';
    parsed->argc = 0;
    char *token = strtok(line, " \t\r\n\v\f");
    if (token == NULL) {
        return ST_EMPTY;
    }
    if (!valid_command(token)) {
        return ST_SYNTAX;
    }
    strncpy(parsed->command, token, CMD_LEN - 1);
    parsed->command[CMD_LEN - 1] = '\0';
    while ((token = strtok(NULL, " \t\r\n\v\f")) != NULL) {
        if (strlen(token) >= TOKEN_LEN || parsed->argc >= MAX_ARGS) {
            return ST_SYNTAX;
        }
        char *equals = strchr(token, '=');
        if (equals == NULL || equals == token || strchr(equals + 1, '=') != NULL) {
            return ST_SYNTAX;
        }
        *equals = '\0';
        char *key = token;
        char *value = equals + 1;
        if (*value == '\0' || !valid_key(key) || strlen(value) >= VAL_LEN) {
            return ST_SYNTAX;
        }
        for (int index = 0; index < parsed->argc; ++index) {
            if (strcmp(parsed->args[index].key, key) == 0) {
                return ST_SYNTAX;
            }
        }
        strncpy(parsed->args[parsed->argc].key, key, KEY_LEN - 1);
        parsed->args[parsed->argc].key[KEY_LEN - 1] = '\0';
        strncpy(parsed->args[parsed->argc].value, value, VAL_LEN - 1);
        parsed->args[parsed->argc].value[VAL_LEN - 1] = '\0';
        parsed->argc += 1;
    }
    return ST_OK;
}

const char *lex_get(const Parsed *parsed, const char *key) {
    for (int index = 0; index < parsed->argc; ++index) {
        if (strcmp(parsed->args[index].key, key) == 0) {
            return parsed->args[index].value;
        }
    }
    return NULL;
}

StatusCode lex_decode_int(const char *raw, int64_t low, int64_t high, int64_t *out) {
    if (raw == NULL || *raw == '\0') {
        return ST_VALUE;
    }
    const char *cursor = raw;
    bool negative = false;
    if (*cursor == '-') {
        negative = true;
        ++cursor;
    }
    if (*cursor == '\0' || *cursor == '+') {
        return ST_VALUE;
    }
    int64_t value = 0;
    while (*cursor != '\0') {
        if (!is_ascii_digit(*cursor)) {
            return ST_VALUE;
        }
        int digit = *cursor - '0';
        if (value > (INT64_MAX - digit) / 10) {
            return ST_RANGE;
        }
        value = value * 10 + digit;
        ++cursor;
    }
    if (negative) {
        value = -value;
    }
    if (value < low || value > high) {
        return ST_RANGE;
    }
    *out = value;
    return ST_OK;
}

StatusCode lex_decode_text(const char *raw, int low, int high, size_t out_size, char *out) {
    int length = (int)(raw == NULL ? 0 : strlen(raw));
    if (raw == NULL || length < low || length > high || out_size <= (size_t)length) {
        return ST_VALUE;
    }
    for (int index = 0; index < length; ++index) {
        char ch = raw[index];
        if (!(is_ascii_letter(ch) || is_ascii_digit(ch) || ch == '_' || ch == '-')) {
            return ST_VALUE;
        }
    }
    memcpy(out, raw, (size_t)length);
    out[length] = '\0';
    return ST_OK;
}

StatusCode lex_check_exact(const Parsed *parsed, const char *const *names, int count) {
    if (parsed->argc != count) {
        return ST_BAD_ARG;
    }
    for (int index = 0; index < count; ++index) {
        if (lex_get(parsed, names[index]) == NULL) {
            return ST_BAD_ARG;
        }
    }
    return ST_OK;
}

StatusCode lex_check_allowed(const Parsed *parsed, const char *const *names, int count) {
    for (int index = 0; index < parsed->argc; ++index) {
        bool found = false;
        for (int name = 0; name < count; ++name) {
            if (strcmp(parsed->args[index].key, names[name]) == 0) {
                found = true;
                break;
            }
        }
        if (!found) {
            return ST_BAD_ARG;
        }
    }
    return ST_OK;
}

StatusCode lex_optional_int(const Parsed *parsed, const char *key, int64_t low,
                            int64_t high, int64_t fallback, int64_t *out) {
    const char *raw = lex_get(parsed, key);
    if (raw == NULL) {
        *out = fallback;
        return ST_OK;
    }
    return lex_decode_int(raw, low, high, out);
}
