#include "common.h"

int lex_tokenize(const char *line, char tokens[][LEX_TOKEN_MAX], int max_tokens) {
    int count = 0;
    size_t at = 0;
    while (line[at] != '\0') {
        while (line[at] != '\0' && isspace((unsigned char)line[at])) {
            at++;
        }
        if (line[at] == '\0') {
            break;
        }
        size_t start = at;
        while (line[at] != '\0' && !isspace((unsigned char)line[at])) {
            at++;
        }
        size_t length = at - start;
        if (count >= max_tokens || length >= LEX_TOKEN_MAX) {
            return -1;
        }
        memcpy(tokens[count], line + start, length);
        tokens[count][length] = '\0';
        count++;
    }
    return count;
}

int lex_decode_pairs(char tokens[][LEX_TOKEN_MAX], int start, int total,
                     Pair pairs[], int max_pairs) {
    int count = 0;
    for (int index = start; index < total; index++) {
        char *equals = strchr(tokens[index], '=');
        if (equals == NULL || equals == tokens[index] || equals[1] == '\0') {
            return -1;
        }
        size_t key_len = (size_t)(equals - tokens[index]);
        if (key_len >= sizeof(pairs[0].key) || count >= max_pairs) {
            return -1;
        }
        for (size_t pos = 0; pos < key_len; pos++) {
            if (isupper((unsigned char)tokens[index][pos])) {
                return -1;
            }
        }
        if (strlen(equals + 1) >= LEX_TOKEN_MAX) {
            return -1;
        }
        memcpy(pairs[count].key, tokens[index], key_len);
        pairs[count].key[key_len] = '\0';
        strcpy(pairs[count].value, equals + 1);
        for (int prior = 0; prior < count; prior++) {
            if (strcmp(pairs[prior].key, pairs[count].key) == 0) {
                return -1;
            }
        }
        count++;
    }
    return count;
}

int lex_parse_int(const char *value, int low, int high, int *out) {
    if (value == NULL || value[0] == '\0') {
        return 0;
    }
    size_t start = value[0] == '-' ? 1 : 0;
    if (value[start] == '\0') {
        return 0;
    }
    for (size_t index = start; value[index] != '\0'; index++) {
        if (!isdigit((unsigned char)value[index])) {
            return 0;
        }
    }
    int64_t number = (int64_t)strtoll(value, NULL, 10);
    if (number < INT_MIN || number > INT_MAX) {
        return 0;
    }
    if (number < low || number > high) {
        return 0;
    }
    *out = (int)number;
    return 1;
}

StatusCode lex_parse_id(const char *value, char out[MAX_ID + 1]) {
    size_t length = strlen(value);
    if (length == 0 || length > MAX_ID) {
        return ST_BAD_ARG;
    }
    for (size_t index = 0; index < length; index++) {
        char ch = value[index];
        bool valid = (ch >= 'A' && ch <= 'Z') || (ch >= '0' && ch <= '9') || ch == '_';
        if (!valid) {
            return ST_BAD_ARG;
        }
    }
    strcpy(out, value);
    return ST_OK;
}

const char *lex_get(Pair pairs[], int count, const char *key) {
    for (int index = 0; index < count; index++) {
        if (strcmp(pairs[index].key, key) == 0) {
            return pairs[index].value;
        }
    }
    return NULL;
}

int lex_args_valid(Pair pairs[], int count, int decoded,
                   const char *allowed[], int allowed_count,
                   const char *required[], int required_count) {
    if (!decoded) {
        return 0;
    }
    for (int index = 0; index < count; index++) {
        int found = 0;
        for (int allow = 0; allow < allowed_count; allow++) {
            if (strcmp(pairs[index].key, allowed[allow]) == 0) {
                found = 1;
                break;
            }
        }
        if (!found) {
            return 0;
        }
    }
    for (int index = 0; index < required_count; index++) {
        if (lex_get(pairs, count, required[index]) == NULL) {
            return 0;
        }
    }
    return 1;
}
