#include "common.h"

int lex_tokenize(const char *line, char tokens[][LEX_TOKEN_LEN], int max_tokens) {
    int count = 0;
    size_t index = 0;
    size_t length = strlen(line);
    while (index < length) {
        while (index < length && (line[index] == ' ' || line[index] == '\t' || line[index] == '\r')) {
            index++;
        }
        if (index >= length) {
            break;
        }
        size_t start = index;
        while (index < length && line[index] != ' ' && line[index] != '\t' && line[index] != '\r') {
            index++;
        }
        if (count < max_tokens) {
            size_t span = index - start;
            if (span >= LEX_TOKEN_LEN) {
                span = LEX_TOKEN_LEN - 1;
            }
            memcpy(tokens[count], line + start, span);
            tokens[count][span] = '\0';
            count++;
        }
    }
    return count;
}

int lex_split_fields(char tokens[][LEX_TOKEN_LEN], int ntokens, LexFields *fields) {
    fields->count = 0;
    for (int i = 0; i < ntokens; i++) {
        char *equal = strchr(tokens[i], '=');
        if (equal == NULL || equal == tokens[i] || equal[1] == '\0') {
            return 0;
        }
        if (fields->count >= LEX_MAX_FIELDS) {
            return 0;
        }
        size_t key_length = (size_t)(equal - tokens[i]);
        if (key_length >= LEX_KEY_LEN || strlen(equal + 1) >= LEX_VALUE_LEN) {
            return 0;
        }
        for (size_t j = 0; j < key_length; j++) {
            fields->items[fields->count].key[j] = (char)tolower((unsigned char)tokens[i][j]);
        }
        fields->items[fields->count].key[key_length] = '\0';
        strcpy(fields->items[fields->count].value, equal + 1);
        for (int j = 0; j < fields->count; j++) {
            if (strcmp(fields->items[j].key, fields->items[fields->count].key) == 0) {
                return 0;
            }
        }
        fields->count++;
    }
    return 1;
}

int lex_parse_i64(const char *text, int64_t *value) {
    size_t index = 0;
    while (text[index] == ' ' || text[index] == '\t') {
        index++;
    }
    int64_t sign = 1;
    if (text[index] == '+' || text[index] == '-') {
        if (text[index] == '-') {
            sign = -1;
        }
        index++;
    }
    if (text[index] == '\0') {
        return 0;
    }
    int64_t magnitude = 0;
    for (; text[index] != '\0'; index++) {
        if (text[index] < '0' || text[index] > '9') {
            return 0;
        }
        int digit = text[index] - '0';
        if (magnitude > (INT64_MAX - digit) / 10) {
            return 0;
        }
        magnitude = magnitude * 10 + digit;
    }
    *value = sign * magnitude;
    return 1;
}

int lex_bounded(const char *text, int64_t low, int64_t high, int64_t *value) {
    int64_t parsed = 0;
    if (!lex_parse_i64(text, &parsed) || parsed < low || parsed > high) {
        return 0;
    }
    *value = parsed;
    return 1;
}

int lex_require_keys(const LexFields *fields, const char *const *required, int nreq,
                     const char *const *optional, int nopt) {
    for (int i = 0; i < fields->count; i++) {
        bool allowed = false;
        for (int j = 0; j < nreq; j++) {
            if (strcmp(fields->items[i].key, required[j]) == 0) {
                allowed = true;
            }
        }
        for (int j = 0; j < nopt; j++) {
            if (strcmp(fields->items[i].key, optional[j]) == 0) {
                allowed = true;
            }
        }
        if (!allowed) {
            return 0;
        }
    }
    for (int j = 0; j < nreq; j++) {
        if (lex_field(fields, required[j]) == NULL) {
            return 0;
        }
    }
    return 1;
}

int lex_valid_token(const char *text, size_t limit, const char *extra) {
    if (text == NULL || text[0] == '\0' || strlen(text) > limit) {
        return 0;
    }
    for (size_t i = 0; text[i] != '\0'; i++) {
        char ch = text[i];
        bool plain = (ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z')
            || (ch >= '0' && ch <= '9') || ch == '_' || ch == '-';
        if (!plain && strchr(extra, ch) == NULL) {
            return 0;
        }
    }
    return 1;
}

const char *lex_field(const LexFields *fields, const char *key) {
    for (int i = 0; i < fields->count; i++) {
        if (strcmp(fields->items[i].key, key) == 0) {
            return fields->items[i].value;
        }
    }
    return NULL;
}
