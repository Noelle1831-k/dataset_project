#include "common.h"

const char *status_name(StatusCode status) {
    switch (status) {
    case ST_OK:
        return "OK";
    case ST_BAD_ARG:
        return "ARG";
    case ST_TYPE:
        return "TYPE";
    case ST_RANGE:
        return "RANGE";
    case ST_UNINIT:
        return "UNINIT";
    case ST_NOT_FOUND:
        return "NOT_FOUND";
    case ST_EXISTS:
        return "EXISTS";
    case ST_LIMIT:
        return "LIMIT";
    case ST_EMPTY:
        return "EMPTY";
    case ST_UNKNOWN:
        return "UNKNOWN";
    }
    return "ARG";
}

static void upper_copy(char *out, size_t size, const char *start, size_t length) {
    size_t index = 0;
    for (; index < length && index + 1 < size; ++index) {
        out[index] = (char)toupper((unsigned char)start[index]);
    }
    out[index] = '\0';
}

StatusCode lex_parse(const char *raw, LexLine *line) {
    const char *cursor = raw;
    const char *start;
    size_t length;
    line->count = 0;
    while (*cursor != '\0' && isspace((unsigned char)*cursor)) {
        ++cursor;
    }
    if (*cursor == '\0') {
        return ST_EMPTY;
    }
    start = cursor;
    while (*cursor != '\0' && !isspace((unsigned char)*cursor)) {
        ++cursor;
    }
    length = (size_t)(cursor - start);
    if (length == 0 || length >= sizeof(line->command)) {
        return ST_BAD_ARG;
    }
    upper_copy(line->command, sizeof(line->command), start, length);
    while (*cursor != '\0') {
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
        length = (size_t)(cursor - start);
        if (length < 3 || line->count >= MAX_FIELDS) {
            return ST_BAD_ARG;
        }
        const char *equals = memchr(start, '=', length);
        if (equals == NULL || equals == start || equals + 1 == cursor) {
            return ST_BAD_ARG;
        }
        size_t key_len = (size_t)(equals - start);
        size_t value_len = length - key_len - 1;
        if (key_len >= sizeof(line->fields[0].key) ||
            value_len >= sizeof(line->fields[0].value)) {
            return ST_BAD_ARG;
        }
        memcpy(line->fields[line->count].key, start, key_len);
        line->fields[line->count].key[key_len] = '\0';
        memcpy(line->fields[line->count].value, equals + 1, value_len);
        line->fields[line->count].value[value_len] = '\0';
        for (int prior = 0; prior < line->count; ++prior) {
            if (strcmp(line->fields[prior].key,
                       line->fields[line->count].key) == 0) {
                return ST_BAD_ARG;
            }
        }
        ++line->count;
    }
    return ST_OK;
}

const char *lex_get(const LexLine *line, const char *key) {
    for (int index = 0; index < line->count; ++index) {
        if (strcmp(line->fields[index].key, key) == 0) {
            return line->fields[index].value;
        }
    }
    return NULL;
}

StatusCode lex_require_fields(const LexLine *line, const char *const *required,
                              int required_count, const char *const *optional,
                              int optional_count) {
    for (int index = 0; index < line->count; ++index) {
        bool known = false;
        for (int req = 0; req < required_count; ++req) {
            if (strcmp(line->fields[index].key, required[req]) == 0) {
                known = true;
            }
        }
        for (int opt = 0; opt < optional_count; ++opt) {
            if (strcmp(line->fields[index].key, optional[opt]) == 0) {
                known = true;
            }
        }
        if (!known) {
            return ST_BAD_ARG;
        }
    }
    for (int req = 0; req < required_count; ++req) {
        if (lex_get(line, required[req]) == NULL) {
            return ST_BAD_ARG;
        }
    }
    return ST_OK;
}

StatusCode lex_parse_int(const char *text, int64_t low, int64_t high,
                         int64_t *value) {
    bool negative = text[0] == '-';
    size_t start = negative ? 1 : 0;
    if (text[start] == '\0') {
        return ST_TYPE;
    }
    int64_t parsed = 0;
    for (size_t index = start; text[index] != '\0'; ++index) {
        char ch = text[index];
        if (ch < '0' || ch > '9') {
            return ST_TYPE;
        }
        if (parsed > INT64_C(1000000000000)) {
            return ST_RANGE;
        }
        parsed = parsed * 10 + (int64_t)(ch - '0');
    }
    if (negative) {
        parsed = -parsed;
    }
    if (parsed < low || parsed > high) {
        return ST_RANGE;
    }
    *value = parsed;
    return ST_OK;
}

StatusCode lex_parse_id(const char *text, char *out) {
    size_t length = strlen(text);
    if (length == 0 || length > MAX_ID_LEN) {
        return ST_BAD_ARG;
    }
    for (size_t index = 0; index < length; ++index) {
        char ch = text[index];
        bool allowed = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z') ||
                       (ch >= '0' && ch <= '9') || ch == '_' || ch == '-';
        if (!allowed) {
            return ST_BAD_ARG;
        }
    }
    memcpy(out, text, length);
    out[length] = '\0';
    return ST_OK;
}

StatusCode lex_parse_choice(const char *text, const char *const *choices,
                            int choice_count, char *out, size_t out_size) {
    size_t length = strlen(text);
    if (length == 0 || length >= out_size) {
        return ST_BAD_ARG;
    }
    for (size_t index = 0; index < length; ++index) {
        out[index] = (char)toupper((unsigned char)text[index]);
    }
    out[length] = '\0';
    for (int index = 0; index < choice_count; ++index) {
        if (strcmp(out, choices[index]) == 0) {
            return ST_OK;
        }
    }
    return ST_BAD_ARG;
}
