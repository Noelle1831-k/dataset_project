#include "common.h"

static bool is_space_char(char ch)
{
    return ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n' || ch == '\v' || ch == '\f';
}

static bool ascii_digit(char ch)
{
    return ch >= '0' && ch <= '9';
}

void lex_tokenize(const char *line, TokenList *list)
{
    const char *cursor = line;
    list->n = 0;
    while (*cursor != '\0' && list->n < MAX_TOKENS + 8) {
        while (*cursor != '\0' && is_space_char(*cursor)) {
            cursor++;
        }
        if (*cursor == '\0') {
            break;
        }
        size_t len = 0;
        while (cursor[len] != '\0' && !is_space_char(cursor[len])) {
            len++;
        }
        if (len >= MAX_TOKEN_LEN) {
            len = MAX_TOKEN_LEN - 1;
        }
        memcpy(list->tok[list->n], cursor, len);
        list->tok[list->n][len] = '\0';
        list->n++;
        cursor += len;
        while (*cursor != '\0' && !is_space_char(*cursor)) {
            cursor++;
        }
    }
}

int lex_key_index(const Fields *fields, const char *key)
{
    int index = 0;
    for (index = 0; index < fields->n; index++) {
        if (strcmp(fields->keys[index], key) == 0) {
            return index;
        }
    }
    return -1;
}

const char *lex_split_pairs(const TokenList *list, Fields *fields)
{
    int index = 0;
    fields->n = 0;
    for (index = 0; index < list->n; index++) {
        const char *token = list->tok[index];
        const char *eq = strchr(token, '=');
        if (eq == NULL || eq == token || *(eq + 1) == '\0') {
            return "BAD_KEY";
        }
        size_t key_len = (size_t)(eq - token);
        if (key_len >= sizeof(fields->keys[0])) {
            return "BAD_KEY";
        }
        char key[32];
        memcpy(key, token, key_len);
        key[key_len] = '\0';
        for (size_t pos = 0; pos < key_len; pos++) {
            key[pos] = (char)tolower((unsigned char)key[pos]);
        }
        if (lex_key_index(fields, key) >= 0) {
            return "DUP_KEY";
        }
        if (fields->n >= MAX_TOKENS) {
            return "TOO_MANY_TOKENS";
        }
        strcpy(fields->keys[fields->n], key);
        snprintf(fields->values[fields->n], MAX_TOKEN_LEN, "%s", eq + 1);
        fields->n++;
    }
    return NULL;
}

bool lex_decode_int(const char *raw, int64_t *out)
{
    if (raw == NULL || *raw == '\0') {
        return false;
    }
    size_t start = 0;
    int64_t sign = 1;
    if (*raw == '+' || *raw == '-') {
        if (*raw == '-') {
            sign = -1;
        }
        start = 1;
    }
    if (raw[start] == '\0') {
        return false;
    }
    int64_t value = 0;
    for (size_t index = start; raw[index] != '\0'; index++) {
        if (!ascii_digit(raw[index])) {
            return false;
        }
        value = value * 10 + (raw[index] - '0');
        if (value > 999999) {
            return false;
        }
    }
    *out = sign * value;
    return true;
}

const char *lex_decode_bounded(const char *raw, int64_t low, int64_t high, int64_t *out)
{
    int64_t value = 0;
    if (!lex_decode_int(raw, &value)) {
        return "BAD_INT";
    }
    if (value < low || value > high) {
        return "RANGE";
    }
    *out = value;
    return NULL;
}

void lex_upper(char *text)
{
    for (size_t index = 0; text[index] != '\0'; index++) {
        text[index] = (char)toupper((unsigned char)text[index]);
    }
}

const char *lex_decode_word(const char *raw, const char *const *allowed, int n_allowed, const char **out)
{
    if (raw == NULL || *raw == '\0') {
        return "BAD_KEY";
    }
    char upper[MAX_TOKEN_LEN];
    snprintf(upper, sizeof(upper), "%s", raw);
    lex_upper(upper);
    for (int index = 0; index < n_allowed; index++) {
        if (strcmp(allowed[index], upper) == 0) {
            *out = allowed[index];
            return NULL;
        }
    }
    return "BAD_VALUE";
}
