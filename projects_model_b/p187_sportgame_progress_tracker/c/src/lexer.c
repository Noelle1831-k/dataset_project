#include "common.h"

static StatusCode syntax_error(void) {
    return ST_SYNTAX;
}

static bool is_space(char ch) {
    return isspace((unsigned char)ch) != 0;
}

static void lowercase_copy(char *dest, const char *source, size_t count) {
    size_t index;
    for (index = 0; index < count; ++index) {
        dest[index] = (char)tolower((unsigned char)source[index]);
    }
    dest[count] = '\0';
}

const char *st_text(StatusCode status) {
    switch (status) {
        case ST_OK: return "OK";
        case ST_SYNTAX: return "SYNTAX";
        case ST_BAD_ARG: return "ARG";
        case ST_NOT_FOUND: return "NOT_FOUND";
        case ST_EMPTY: return "EMPTY";
        case ST_EXISTS: return "EXISTS";
        case ST_BAD_SPORT: return "SPORT";
        case ST_BAD_ID: return "ID";
        default: return "UNKNOWN_CMD";
    }
}

StatusCode lex_parse_line(const char *line, LexLine *out) {
    const char *cursor = line;
    bool first = true;
    out->count = 0;
    out->command[0] = '\0';
    while (*cursor != '\0' && is_space(*cursor)) {
        ++cursor;
    }
    if (*cursor == '\0') {
        return ST_OK;
    }
    while (*cursor != '\0') {
        char token[TOKEN_CAP];
        size_t length = 0;
        while (*cursor != '\0' && !is_space(*cursor)) {
            if (length + 1 >= TOKEN_CAP) {
                return syntax_error();
            }
            token[length++] = *cursor++;
        }
        token[length] = '\0';
        if (first) {
            if (length >= ID_CAP) {
                return syntax_error();
            }
            for (size_t index = 0; index <= length; ++index) {
                out->command[index] = (char)toupper((unsigned char)token[index]);
            }
            first = false;
        } else {
            const char *equal = strchr(token, '=');
            const char *second = equal == NULL ? NULL : strchr(equal + 1, '=');
            if (equal == NULL || equal == token || equal[1] == '\0' || second != NULL) {
                return syntax_error();
            }
            if (out->count >= LEX_MAX_TOKENS) {
                return syntax_error();
            }
            size_t key_length = (size_t)(equal - token);
            size_t value_length = length - key_length - 1;
            if (key_length == 0 || key_length >= ID_CAP || value_length >= TOKEN_CAP) {
                return syntax_error();
            }
            lowercase_copy(out->keys[out->count], token, key_length);
            for (size_t index = 0; index < value_length; ++index) {
                out->values[out->count][index] = equal[1 + index];
            }
            out->values[out->count][value_length] = '\0';
            for (int index = 0; index < out->count; ++index) {
                if (strcmp(out->keys[index], out->keys[out->count]) == 0) {
                    return syntax_error();
                }
            }
            out->count += 1;
        }
        while (*cursor != '\0' && is_space(*cursor)) {
            ++cursor;
        }
    }
    return ST_OK;
}

const char *lex_value(const LexLine *line, const char *key) {
    for (int index = 0; index < line->count; ++index) {
        if (strcmp(line->keys[index], key) == 0) {
            return line->values[index];
        }
    }
    return NULL;
}

StatusCode lex_read_id(const char *text, char *dest, size_t cap) {
    size_t length;
    if (text == NULL) {
        return ST_BAD_ID;
    }
    length = strlen(text);
    if (length < 1 || length > 16 || length >= cap) {
        return ST_BAD_ID;
    }
    for (size_t index = 0; index < length; ++index) {
        if (!(isalnum((unsigned char)text[index]) || text[index] == '_' || text[index] == '-')) {
            return ST_BAD_ID;
        }
    }
    memcpy(dest, text, length + 1);
    return ST_OK;
}

StatusCode lex_read_bounded(const char *text, int64_t low, int64_t high, int64_t *out) {
    size_t index = 0;
    bool negative = false;
    int64_t value = 0;
    if (text == NULL || text[0] == '\0') {
        return ST_BAD_ARG;
    }
    if (text[index] == '+' || text[index] == '-') {
        negative = text[index] == '-';
        ++index;
    }
    if (text[index] == '\0') {
        return ST_BAD_ARG;
    }
    for (; text[index] != '\0'; ++index) {
        int digit;
        if (!isdigit((unsigned char)text[index])) {
            return ST_BAD_ARG;
        }
        digit = text[index] - '0';
        if (value > (INT64_MAX - digit) / 10) {
            return ST_BAD_ARG;
        }
        value = value * 10 + digit;
    }
    if (negative) {
        value = -value;
    }
    if (value < low || value > high) {
        return ST_BAD_ARG;
    }
    *out = value;
    return ST_OK;
}

bool lex_require_exact(const LexLine *line, const char *const *keys, int key_count) {
    if (line->count != key_count) {
        return false;
    }
    for (int index = 0; index < key_count; ++index) {
        if (lex_value(line, keys[index]) == NULL) {
            return false;
        }
    }
    return true;
}

bool lex_require_optional(const LexLine *line, const char *const *required, int required_count,
                          const char *const *optional, int optional_count) {
    for (int index = 0; index < line->count; ++index) {
        bool allowed = false;
        for (int check = 0; check < required_count; ++check) {
            if (strcmp(line->keys[index], required[check]) == 0) {
                allowed = true;
            }
        }
        for (int check = 0; check < optional_count; ++check) {
            if (strcmp(line->keys[index], optional[check]) == 0) {
                allowed = true;
            }
        }
        if (!allowed) {
            return false;
        }
    }
    for (int index = 0; index < required_count; ++index) {
        if (lex_value(line, required[index]) == NULL) {
            return false;
        }
    }
    return true;
}
