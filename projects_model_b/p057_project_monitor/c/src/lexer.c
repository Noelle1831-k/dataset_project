#include "common.h"

bool lex_split(const char *line, TokenList *tokens, const char **err) {
    const char *cursor = line;
    tokens->count = 0;
    while (*cursor != '\0') {
        while (*cursor != '\0' && isspace((unsigned char)*cursor)) {
            cursor++;
        }
        if (*cursor == '\0') {
            break;
        }
        if (tokens->count >= TOKENS_MAX) {
            *err = "SYNTAX";
            return false;
        }
        int length = 0;
        while (*cursor != '\0' && !isspace((unsigned char)*cursor)) {
            if (length >= TOKEN_MAX - 1) {
                *err = "SYNTAX";
                return false;
            }
            tokens->items[tokens->count][length++] = *cursor++;
        }
        tokens->items[tokens->count][length] = '\0';
        tokens->count++;
    }
    return true;
}

bool lex_int(const char *text, int64_t low, int64_t high, int64_t *out,
             const char **err) {
    const char *cursor = text;
    bool negative = false;
    if (*cursor == '+' || *cursor == '-') {
        negative = *cursor == '-';
        cursor++;
    }
    if (*cursor == '\0') {
        *err = "INT";
        return false;
    }
    int64_t value = 0;
    while (*cursor != '\0') {
        if (!isdigit((unsigned char)*cursor)) {
            *err = "INT";
            return false;
        }
        int digit = *cursor - '0';
        if (value > (INT64_MAX - digit) / 10) {
            *err = "INT";
            return false;
        }
        value = value * 10 + digit;
        cursor++;
    }
    if (negative) {
        value = -value;
    }
    if (value < low || value > high) {
        *err = "RANGE";
        return false;
    }
    *out = value;
    return true;
}

bool lex_id(const char *text, char out[ID_BUF], const char **err) {
    size_t length = strlen(text);
    if (length == 0 || length > ID_MAX) {
        *err = "ID";
        return false;
    }
    for (size_t index = 0; index < length; index++) {
        char ch = text[index];
        if (!isalnum((unsigned char)ch) && ch != '_' && ch != '-') {
            *err = "ID";
            return false;
        }
    }
    memcpy(out, text, length + 1);
    return true;
}

bool lex_pair(const char *text, char key[32], char value[TOKEN_MAX],
              const char **err) {
    const char *split = strchr(text, '=');
    if (split == NULL || split == text) {
        *err = "SYNTAX";
        return false;
    }
    size_t key_length = (size_t)(split - text);
    size_t value_length = strlen(split + 1);
    if (key_length >= 32 || value_length >= TOKEN_MAX) {
        *err = "SYNTAX";
        return false;
    }
    memcpy(key, text, key_length);
    key[key_length] = '\0';
    memcpy(value, split + 1, value_length + 1);
    return true;
}

bool lex_enum(const char *text, const char *const *choices, int count,
              char out[32], const char **err) {
    size_t length = strlen(text);
    if (length >= 16) {
        *err = "VALUE";
        return false;
    }
    for (size_t index = 0; index < length; index++) {
        out[index] = (char)tolower((unsigned char)text[index]);
    }
    out[length] = '\0';
    for (int index = 0; index < count; index++) {
        if (strcmp(out, choices[index]) == 0) {
            return true;
        }
    }
    *err = "VALUE";
    return false;
}
