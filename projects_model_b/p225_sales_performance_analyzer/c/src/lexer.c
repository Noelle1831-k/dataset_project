#include "common.h"

static int is_digit_char(char ch) {
    return ch >= '0' && ch <= '9';
}

static int is_letter_char(char ch) {
    return (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z');
}

static int is_name_char(char ch) {
    return is_letter_char(ch) || is_digit_char(ch) || ch == '_' || ch == '-';
}

static int is_key_char(char ch) {
    return (ch >= 'a' && ch <= 'z') || is_digit_char(ch) || ch == '_';
}

int lex_tokenize(const char *line, char tokens[][MAX_TOKEN], int max_tokens) {
    const char *cursor = line;
    int count = 0;
    while (*cursor != '\0') {
        while (*cursor != '\0' && isspace((unsigned char)*cursor)) {
            cursor += 1;
        }
        if (*cursor == '\0') {
            break;
        }
        const char *start = cursor;
        while (*cursor != '\0' && !isspace((unsigned char)*cursor)) {
            cursor += 1;
        }
        size_t length = (size_t)(cursor - start);
        if (count >= max_tokens) {
            return -1;
        }
        if (length >= MAX_TOKEN) {
            length = MAX_TOKEN - 1;
        }
        memcpy(tokens[count], start, length);
        tokens[count][length] = '\0';
        count += 1;
    }
    return count;
}

StatusCode lex_split(char tokens[][MAX_TOKEN], int count, char *verb, int *arg_start) {
    if (count <= 0) {
        return ST_SYNTAX;
    }
    size_t length = strlen(tokens[0]);
    if (length == 0 || length >= MAX_KEY) {
        return ST_SYNTAX;
    }
    size_t index = 0;
    for (index = 0; index < length; index += 1) {
        char ch = tokens[0][index];
        if (!is_letter_char(ch)) {
            return ST_SYNTAX;
        }
        verb[index] = (char)toupper((unsigned char)ch);
    }
    verb[length] = '\0';
    *arg_start = 1;
    return ST_OK;
}

StatusCode lex_fields(char tokens[][MAX_TOKEN], int start, int count, Fields *out) {
    int index = 0;
    out->count = 0;
    for (index = start; index < count; index += 1) {
        char *token = tokens[index];
        char *equals = strchr(token, '=');
        if (equals == NULL) {
            return ST_SYNTAX;
        }
        size_t key_len = (size_t)(equals - token);
        if (key_len == 0 || key_len >= MAX_KEY) {
            return ST_SYNTAX;
        }
        size_t pos = 0;
        for (pos = 0; pos < key_len; pos += 1) {
            if (!is_key_char(token[pos])) {
                return ST_SYNTAX;
            }
        }
        if (out->count >= MAX_FIELDS) {
            return ST_BAD_ARG;
        }
        char key[MAX_KEY];
        memcpy(key, token, key_len);
        key[key_len] = '\0';
        int duplicate = 0;
        for (pos = 0; pos < (size_t)out->count; pos += 1) {
            if (strcmp(out->items[pos].key, key) == 0) {
                duplicate = 1;
            }
        }
        if (duplicate) {
            return ST_BAD_ARG;
        }
        const char *value = equals + 1;
        size_t value_len = strlen(value);
        if (value_len == 0 || value_len >= MAX_VALUE) {
            return ST_BAD_ARG;
        }
        strcpy(out->items[out->count].key, key);
        memcpy(out->items[out->count].value, value, value_len + 1);
        out->count += 1;
    }
    return ST_OK;
}

const char *lex_value(const Fields *fields, const char *key) {
    int index = 0;
    for (index = 0; index < fields->count; index += 1) {
        if (strcmp(fields->items[index].key, key) == 0) {
            return fields->items[index].value;
        }
    }
    return NULL;
}

StatusCode lex_require(const Fields *fields, const char *const *required, int required_count) {
    int index = 0;
    for (index = 0; index < required_count; index += 1) {
        if (lex_value(fields, required[index]) == NULL) {
            return ST_BAD_ARG;
        }
    }
    for (index = 0; index < fields->count; index += 1) {
        int known = 0;
        int pos = 0;
        for (pos = 0; pos < required_count; pos += 1) {
            if (strcmp(fields->items[index].key, required[pos]) == 0) {
                known = 1;
            }
        }
        if (!known) {
            return ST_BAD_ARG;
        }
    }
    return ST_OK;
}

StatusCode lex_int(const char *raw, int64_t low, int64_t high, int64_t *out) {
    const char *cursor = raw;
    int negative = 0;
    if (*cursor == '-') {
        negative = 1;
        cursor += 1;
    }
    if (*cursor == '\0') {
        return ST_BAD_ARG;
    }
    const char *body = cursor;
    while (*cursor != '\0') {
        if (!is_digit_char(*cursor)) {
            return ST_BAD_ARG;
        }
        cursor += 1;
    }
    size_t length = strlen(body);
    if (length > 1 && body[0] == '0') {
        return ST_BAD_ARG;
    }
    if (length > 12) {
        return ST_BAD_ARG;
    }
    int64_t value = 0;
    for (cursor = body; *cursor != '\0'; cursor += 1) {
        value = value * 10 + (int64_t)(*cursor - '0');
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

StatusCode lex_name(const char *raw, char *out) {
    size_t length = strlen(raw);
    if (length == 0 || length > MAX_NAME) {
        return ST_BAD_ARG;
    }
    size_t index = 0;
    for (index = 0; index < length; index += 1) {
        if (!is_name_char(raw[index])) {
            return ST_BAD_ARG;
        }
    }
    memcpy(out, raw, length + 1);
    return ST_OK;
}

StatusCode lex_choice(const char *raw, const char *const *allowed, int count, char *out) {
    size_t length = strlen(raw);
    if (length == 0 || length >= MAX_KEY) {
        return ST_BAD_ARG;
    }
    char upper[MAX_KEY];
    size_t index = 0;
    for (index = 0; index < length; index += 1) {
        upper[index] = (char)toupper((unsigned char)raw[index]);
    }
    upper[length] = '\0';
    for (index = 0; index < (size_t)count; index += 1) {
        if (strcmp(allowed[index], upper) == 0) {
            strcpy(out, upper);
            return ST_OK;
        }
    }
    return ST_BAD_ARG;
}
