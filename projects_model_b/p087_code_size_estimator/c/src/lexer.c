#include "common.h"

#include <string.h>

bool lex_split(const char *line, LexLine *out) {
    size_t index = 0;
    int count = 0;
    out->count = 0;
    while (line[index] != '\0') {
        while (line[index] != '\0' && isspace((unsigned char)line[index])) {
            index += 1;
        }
        if (line[index] == '\0') {
            break;
        }
        if (count >= LEX_MAX_TOKENS) {
            return false;
        }
        size_t used = 0;
        while (line[index] != '\0' && !isspace((unsigned char)line[index])) {
            if (used + 1 >= LEX_TOKEN_CAPACITY) {
                return false;
            }
            out->tokens[count][used] = line[index];
            used += 1;
            index += 1;
        }
        out->tokens[count][used] = '\0';
        count += 1;
    }
    out->count = count;
    return true;
}

bool lex_pair(const char *token, char *key, size_t key_cap,
              char *value, size_t value_cap) {
    const char *eq = strchr(token, '=');
    if (eq == NULL || eq == token || eq[1] == '\0') {
        return false;
    }
    if (strchr(eq + 1, '=') != NULL) {
        return false;
    }
    size_t key_len = (size_t)(eq - token);
    if (key_len + 1 > key_cap) {
        return false;
    }
    for (size_t index = 0; index < key_len; index += 1) {
        key[index] = (char)tolower((unsigned char)token[index]);
    }
    key[key_len] = '\0';
    size_t value_len = strlen(eq + 1);
    if (value_len + 1 > value_cap) {
        return false;
    }
    memcpy(value, eq + 1, value_len + 1);
    return true;
}

bool lex_int(const char *raw, int64_t *value) {
    size_t index = 0;
    bool negative = false;
    if (raw[0] == '\0') {
        return false;
    }
    if (raw[0] == '+' || raw[0] == '-') {
        negative = raw[0] == '-';
        index = 1;
    }
    if (raw[index] == '\0' || strlen(raw + index) > 15) {
        return false;
    }
    int64_t parsed = 0;
    while (raw[index] != '\0') {
        if (raw[index] < '0' || raw[index] > '9') {
            return false;
        }
        parsed = parsed * 10 + (int64_t)(raw[index] - '0');
        index += 1;
    }
    *value = negative ? -parsed : parsed;
    return true;
}

bool lex_bounded(const char *raw, int64_t low, int64_t high, int64_t *value) {
    int64_t parsed = 0;
    if (!lex_int(raw, &parsed) || parsed < low || parsed > high) {
        return false;
    }
    *value = parsed;
    return true;
}

bool lex_valid_id(const char *raw) {
    size_t length = strlen(raw);
    if (length == 0 || length > 16) {
        return false;
    }
    for (size_t index = 0; index < length; index += 1) {
        const char ch = raw[index];
        if (index == 0) {
            if (!isalnum((unsigned char)ch) || (unsigned char)ch > 127) {
                return false;
            }
        } else if (!isalnum((unsigned char)ch) && ch != '_' && ch != '-') {
            return false;
        } else if ((unsigned char)ch > 127) {
            return false;
        }
    }
    return true;
}

bool lex_valid_key(const char *raw) {
    if (raw[0] == '\0') {
        return false;
    }
    for (size_t index = 0; raw[index] != '\0'; index += 1) {
        if (raw[index] < 'a' || raw[index] > 'z') {
            return false;
        }
    }
    return true;
}
