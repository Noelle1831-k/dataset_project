#include "common.h"

static bool lex_ident_char(char ch)
{
    return (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z') ||
           (ch >= '0' && ch <= '9') || ch == '_' || ch == '-';
}

size_t lex_tokenize(const char *line, char tokens[][LEX_TOKEN_MAX], size_t max_tokens)
{
    size_t total = 0;
    const char *cursor = line;
    while (*cursor != '\0') {
        while (*cursor != '\0' && isspace((unsigned char)*cursor)) {
            cursor++;
        }
        if (*cursor == '\0') {
            break;
        }
        const char *start = cursor;
        while (*cursor != '\0' && !isspace((unsigned char)*cursor)) {
            cursor++;
        }
        if (total < max_tokens) {
            size_t length = (size_t)(cursor - start);
            if (length >= LEX_TOKEN_MAX) {
                length = LEX_TOKEN_MAX - 1;
            }
            memcpy(tokens[total], start, length);
            tokens[total][length] = '\0';
        }
        total++;
    }
    return total;
}

bool lex_parse_int(const char *raw, int64_t *value)
{
    if (raw == NULL || *raw == '\0' || strlen(raw) > 12) {
        return false;
    }
    size_t index = raw[0] == '-' ? 1 : 0;
    if (raw[index] == '\0') {
        return false;
    }
    for (size_t i = index; raw[i] != '\0'; i++) {
        if (raw[i] < '0' || raw[i] > '9') {
            return false;
        }
    }
    char *end = NULL;
    int64_t parsed = strtoll(raw, &end, 10);
    if (end == NULL || *end != '\0') {
        return false;
    }
    *value = parsed;
    return true;
}

bool lex_split_pair(const char *token, char *key, size_t key_cap,
                    char *value, size_t value_cap)
{
    const char *equals = strchr(token, '=');
    if (equals == NULL || equals == token || equals[1] == '\0') {
        return false;
    }
    if (strchr(equals + 1, '=') != NULL) {
        return false;
    }
    size_t key_len = (size_t)(equals - token);
    size_t value_len = strlen(equals + 1);
    if (key_len >= key_cap || value_len >= value_cap) {
        return false;
    }
    memcpy(key, token, key_len);
    key[key_len] = '\0';
    memcpy(value, equals + 1, value_len);
    value[value_len] = '\0';
    return true;
}

bool lex_valid_ident(const char *raw, size_t max_len)
{
    if (raw == NULL) {
        return false;
    }
    size_t length = strlen(raw);
    if (length == 0 || length > max_len) {
        return false;
    }
    for (size_t i = 0; i < length; i++) {
        if (!lex_ident_char(raw[i])) {
            return false;
        }
    }
    return true;
}

void lex_upper(char *text)
{
    for (size_t i = 0; text[i] != '\0'; i++) {
        text[i] = (char)toupper((unsigned char)text[i]);
    }
}
