#include "common.h"

static bool is_ascii_digit(char ch) {
    return ch >= '0' && ch <= '9';
}

void lex_split(char *line, TokenList *out) {
    size_t index = 0;
    out->count = 0;
    out->overflow = false;
    while (line[index] != '\0') {
        while (line[index] != '\0' &&
               isspace((unsigned char)line[index])) {
            line[index] = '\0';
            index += 1;
        }
        if (line[index] == '\0') {
            break;
        }
        if (out->count < SC_MAX_TOKENS) {
            out->tokens[out->count] = &line[index];
            out->count += 1;
        } else {
            out->overflow = true;
        }
        while (line[index] != '\0' &&
               !isspace((unsigned char)line[index])) {
            index += 1;
        }
    }
}

void lex_upper(const char *source, char *dest, size_t capacity) {
    size_t index = 0;
    if (capacity == 0) {
        return;
    }
    while (source[index] != '\0' && index + 1 < capacity) {
        dest[index] = (char)toupper((unsigned char)source[index]);
        index += 1;
    }
    dest[index] = '\0';
}

bool lex_parse_int(const char *token, int64_t *value) {
    size_t length = strlen(token);
    size_t index = 0;
    bool negative = false;
    int64_t parsed = 0;
    if (length == 0 || length > 12) {
        return false;
    }
    if (token[index] == '+' || token[index] == '-') {
        negative = token[index] == '-';
        index += 1;
    }
    if (token[index] == '\0') {
        return false;
    }
    for (; token[index] != '\0'; index += 1) {
        if (!is_ascii_digit(token[index])) {
            return false;
        }
        parsed = parsed * 10 + (token[index] - '0');
        if (parsed > 1000000000LL) {
            return false;
        }
    }
    *value = negative ? -parsed : parsed;
    return true;
}

bool lex_clean_id(const char *token, char out[SC_ID_SIZE]) {
    size_t length = strlen(token);
    size_t index = 0;
    if (length == 0 || length >= SC_ID_SIZE) {
        return false;
    }
    for (; index < length; index += 1) {
        char ch = (char)tolower((unsigned char)token[index]);
        bool lower = ch >= 'a' && ch <= 'z';
        bool digit = ch >= '0' && ch <= '9';
        if (!lower && !digit && ch != '-' && ch != '_') {
            return false;
        }
        out[index] = ch;
    }
    out[length] = '\0';
    return true;
}

bool lex_clean_zone(const char *token, char out[SC_ZONE_SIZE]) {
    size_t length = strlen(token);
    size_t index = 0;
    if (length == 0 || length >= SC_ZONE_SIZE) {
        return false;
    }
    for (; index < length; index += 1) {
        char ch = (char)tolower((unsigned char)token[index]);
        bool lower = ch >= 'a' && ch <= 'z';
        bool digit = ch >= '0' && ch <= '9';
        if (!lower && !digit && ch != '-') {
            return false;
        }
        out[index] = ch;
    }
    out[length] = '\0';
    return true;
}

bool lex_parse_kv(const char *token, KeyValue *out) {
    const char *equals = strchr(token, '=');
    const char *second = equals == NULL ? NULL : strchr(equals + 1, '=');
    size_t key_length = 0;
    size_t value_length = 0;
    size_t index = 0;
    if (equals == NULL || second != NULL) {
        return false;
    }
    key_length = (size_t)(equals - token);
    value_length = strlen(equals + 1);
    if (key_length == 0 || key_length >= sizeof(out->key) ||
        value_length == 0 || value_length >= sizeof(out->value)) {
        return false;
    }
    for (index = 0; index < key_length; index += 1) {
        out->key[index] =
            (char)tolower((unsigned char)token[index]);
    }
    out->key[key_length] = '\0';
    memcpy(out->value, equals + 1, value_length + 1);
    return true;
}
