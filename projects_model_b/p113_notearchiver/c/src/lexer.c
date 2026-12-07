#include "common.h"

static const char *const STATUS_TEXT[] = {
    "OK",
    "ERR ARG",
    "ERR NOT_FOUND",
    "ERR EMPTY",
    "ERR KEY",
    "ERR DUP",
    "ERR STATE",
    "ERR RANGE",
};

const char *lex_status_text(StatusCode code) {
    const int index = (int)code;
    if (index < 0 || index >= (int)(sizeof(STATUS_TEXT) / sizeof(STATUS_TEXT[0]))) {
        return "ERR ARG";
    }
    return STATUS_TEXT[index];
}

bool lex_valid_ident(const char *text) {
    if (text == NULL) {
        return false;
    }
    const size_t len = strlen(text);
    if (len == 0 || len > NA_MAX_IDENT) {
        return false;
    }
    for (size_t i = 0; i < len; ++i) {
        const int ch = tolower((unsigned char)text[i]);
        const bool ok = (ch >= 'a' && ch <= 'z') || (ch >= '0' && ch <= '9')
                        || ch == '_' || ch == '-';
        if (!ok) {
            return false;
        }
    }
    return true;
}

bool lex_decode_int(const char *text, int64_t low, int64_t high, int64_t *out) {
    if (text == NULL || text[0] == '\0') {
        return false;
    }
    const char *digits = text;
    if (text[0] == '+' || text[0] == '-') {
        if (text[1] == '\0') {
            return false;
        }
        digits += 1;
    }
    for (const char *cursor = digits; *cursor != '\0'; ++cursor) {
        if (!isdigit((unsigned char)*cursor)) {
            return false;
        }
    }
    const int64_t value = (int64_t)strtoll(text, NULL, 10);
    if (value < low || value > high) {
        return false;
    }
    *out = value;
    return true;
}

bool lex_decode_tags(const char *text, char (*tags)[NA_TAG_LEN + 1], int *count) {
    if (text == NULL || text[0] == '\0') {
        return false;
    }
    const char *cursor = text;
    int total = 0;
    for (;;) {
        const char *comma = strchr(cursor, ',');
        const size_t len = comma == NULL ? strlen(cursor) : (size_t)(comma - cursor);
        if (len == 0 || len > NA_TAG_LEN) {
            return false;
        }
        char item[NA_TAG_LEN + 1];
        memcpy(item, cursor, len);
        item[len] = '\0';
        if (!lex_valid_ident(item)) {
            return false;
        }
        bool seen = false;
        for (int i = 0; i < total; ++i) {
            if (strcmp(tags[i], item) == 0) {
                seen = true;
                break;
            }
        }
        if (!seen) {
            if (total >= NA_MAX_TAGS) {
                return false;
            }
            memcpy(tags[total], item, len + 1);
            total += 1;
        }
        if (comma == NULL) {
            break;
        }
        cursor = comma + 1;
    }
    *count = total;
    return true;
}

const char *lex_find(const Request *request, const char *key) {
    for (int i = 0; i < request->count; ++i) {
        if (strcmp(request->keys[i], key) == 0) {
            return request->values[i];
        }
    }
    return NULL;
}

bool lex_has(const Request *request, const char *key) {
    return lex_find(request, key) != NULL;
}

StatusCode lex_parse_line(const char *line, Request *request) {
    char buffer[NA_LINE_MAX];
    request->count = 0;
    snprintf(buffer, sizeof(buffer), "%s", line);
    char *token = strtok(buffer, " \t\r\n");
    if (token == NULL) {
        return ST_BAD_ARG;
    }
    const size_t verb_len = strlen(token);
    if (verb_len > NA_MAX_IDENT) {
        return ST_BAD_ARG;
    }
    for (size_t i = 0; i <= verb_len; ++i) {
        request->verb[i] = (char)toupper((unsigned char)token[i]);
    }
    if (!lex_valid_ident(request->verb)) {
        return ST_BAD_ARG;
    }
    while ((token = strtok(NULL, " \t\r\n")) != NULL) {
        char *equals = strchr(token, '=');
        if (equals == NULL) {
            return ST_BAD_ARG;
        }
        *equals = '\0';
        const char *raw_key = token;
        const char *raw_value = equals + 1;
        if (!lex_valid_ident(raw_key) || request->count >= NA_MAX_PAIRS) {
            return ST_BAD_KEY;
        }
        char key[NA_MAX_IDENT + 1];
        const size_t key_len = strlen(raw_key);
        for (size_t i = 0; i <= key_len; ++i) {
            key[i] = (char)tolower((unsigned char)raw_key[i]);
        }
        if (lex_has(request, key)) {
            return ST_BAD_KEY;
        }
        snprintf(request->keys[request->count], NA_MAX_IDENT + 1, "%s", key);
        snprintf(request->values[request->count], NA_MAX_VALUE, "%s", raw_value);
        request->count += 1;
    }
    return ST_OK;
}
