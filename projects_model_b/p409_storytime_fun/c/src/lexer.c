#include "common.h"

StatusCode lex_split_line(const char *line, char tokens[][TOKEN_LEN], int *count) {
    const char *cursor = line;
    int used = 0;
    while (*cursor != '\0') {
        while (*cursor != '\0' && isspace((unsigned char)*cursor)) cursor++;
        if (*cursor == '\0') break;
        if (used >= MAX_PARTS) return ST_BAD_ARG;
        size_t length = 0;
        while (*cursor != '\0' && !isspace((unsigned char)*cursor)) {
            if (length + 1 >= TOKEN_LEN) return ST_BAD_ARG;
            tokens[used][length++] = *cursor++;
        }
        tokens[used][length] = '\0';
        used++;
    }
    *count = used;
    return ST_OK;
}

StatusCode lex_decode_pairs(char tokens[][TOKEN_LEN], int count, Pair *pairs,
                            int *pair_count) {
    int used = 0;
    char key[24];
    for (int i = 1; i < count; i++) {
        const char *token = tokens[i];
        const char *equals = strchr(token, '=');
        if (equals == NULL || equals == token || equals[1] == '\0') return ST_SYNTAX;
        size_t key_len = (size_t)(equals - token);
        if (key_len >= sizeof(key)) return ST_SYNTAX;
        for (size_t j = 0; j < key_len; j++) {
            char ch = token[j];
            if (!((ch >= 'a' && ch <= 'z') || (ch >= '0' && ch <= '9') || ch == '_')) {
                return ST_SYNTAX;
            }
            key[j] = ch;
        }
        key[key_len] = '\0';
        if (!lex_valid_ident(key, 16)) return ST_SYNTAX;
        for (int j = 0; j < used; j++) {
            if (strcmp(pairs[j].key, key) == 0) return ST_SYNTAX;
        }
        if (used >= MAX_PAIRS) return ST_SYNTAX;
        strcpy(pairs[used].key, key);
        strcpy(pairs[used].value, equals + 1);
        used++;
    }
    *pair_count = used;
    return ST_OK;
}

bool lex_parse_i64(const char *text, int64_t *value) {
    if (text == NULL || text[0] == '\0') return false;
    int64_t result = 0;
    for (const char *cursor = text; *cursor != '\0'; cursor++) {
        if (*cursor < '0' || *cursor > '9') return false;
        int digit = *cursor - '0';
        if (result > (INT64_MAX - digit) / 10) return false;
        result = result * 10 + digit;
    }
    *value = result;
    return true;
}

bool lex_valid_ident(const char *text, size_t maximum) {
    if (text == NULL || text[0] == '\0' || strlen(text) > maximum) return false;
    for (const char *cursor = text; *cursor != '\0'; cursor++) {
        unsigned char ch = (unsigned char)*cursor;
        if (!isalnum(ch) && ch != '-' && ch != '_') return false;
    }
    return true;
}

bool lex_in_range(int64_t value, int64_t low, int64_t high) {
    return value >= low && value <= high;
}

const char *lex_get(const Pair *pairs, int count, const char *key) {
    for (int i = 0; i < count; i++) {
        if (strcmp(pairs[i].key, key) == 0) return pairs[i].value;
    }
    return NULL;
}

bool lex_missing(const Pair *pairs, int count, const char *key) {
    const char *value = lex_get(pairs, count, key);
    return value == NULL || value[0] == '\0';
}

void lex_upper(char *text) {
    for (char *cursor = text; *cursor != '\0'; cursor++) {
        *cursor = (char)toupper((unsigned char)*cursor);
    }
}
