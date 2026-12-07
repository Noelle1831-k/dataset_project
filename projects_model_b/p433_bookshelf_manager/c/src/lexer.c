#include "common.h"

static bool ascii_alpha(char ch) {
    return (ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z');
}

static bool ascii_digit(char ch) {
    return ch >= '0' && ch <= '9';
}

bool lex_valid_word(const char *value, size_t limit) {
    size_t index;
    size_t length;
    if (value == NULL || limit == 0) {
        return false;
    }
    length = strlen(value);
    if (length == 0 || length > limit) {
        return false;
    }
    for (index = 0; index < length; ++index) {
        char ch = value[index];
        if (!ascii_alpha(ch) && !ascii_digit(ch) && ch != '.' && ch != '_' && ch != '-') {
            return false;
        }
    }
    return true;
}

TokenList lex_tokenize(const char *line) {
    TokenList list;
    const char *cursor;
    size_t capacity = 32;
    list.items = NULL;
    list.count = 0;
    if (line == NULL) {
        return list;
    }
    list.items = (char **)malloc(capacity * sizeof(char *));
    if (list.items == NULL) {
        return list;
    }
    cursor = line;
    while (*cursor != '\0') {
        const char *start;
        size_t length;
        char *copy;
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
        if ((size_t)list.count + 1 >= capacity) {
            size_t next = capacity * 2;
            char **grown = (char **)realloc(list.items, next * sizeof(char *));
            if (grown == NULL) {
                break;
            }
            list.items = grown;
            capacity = next;
        }
        copy = (char *)malloc(length + 1);
        if (copy == NULL) {
            break;
        }
        memcpy(copy, start, length);
        copy[length] = '\0';
        list.items[list.count++] = copy;
    }
    return list;
}

void lex_free_tokens(TokenList *tokens) {
    int index;
    if (tokens == NULL) {
        return;
    }
    for (index = 0; index < tokens->count; ++index) {
        free(tokens->items[index]);
    }
    free(tokens->items);
    tokens->items = NULL;
    tokens->count = 0;
}

NumResult lex_parse_int(const char *text, int64_t low, int64_t high) {
    NumResult result;
    size_t index = 0;
    bool negative = false;
    unsigned long long magnitude = 0;
    result.status = ST_OK;
    result.value = 0;
    if (text == NULL || text[0] == '\0') {
        result.status = ST_BAD_ARG;
        return result;
    }
    if (text[0] == '-') {
        negative = true;
        index = 1;
    }
    if (text[index] == '\0') {
        result.status = ST_BAD_ARG;
        return result;
    }
    for (; text[index] != '\0'; ++index) {
        char ch = text[index];
        if (!ascii_digit(ch)) {
            result.status = ST_BAD_ARG;
            return result;
        }
        magnitude = magnitude * 10u + (unsigned long long)(ch - '0');
        if (magnitude > 100000000000000000ULL) {
            result.status = ST_RANGE;
            return result;
        }
    }
    result.value = negative ? -(int64_t)magnitude : (int64_t)magnitude;
    if (result.value < low || result.value > high) {
        result.status = ST_RANGE;
    }
    return result;
}

Decoded lex_parse_kv(const TokenList *tokens) {
    Decoded decoded;
    int index;
    decoded.ok = false;
    decoded.error = NULL;
    decoded.fields.count = 0;
    for (index = 0; index < tokens->count; ++index) {
        const char *token = tokens->items[index];
        const char *equals = strchr(token, '=');
        const char *second;
        size_t key_length;
        size_t value_length;
        size_t pos;
        if (equals == NULL || equals == token || equals[1] == '\0') {
            decoded.error = "ERR SYNTAX";
            return decoded;
        }
        second = strchr(equals + 1, '=');
        if (second != NULL) {
            decoded.error = "ERR SYNTAX";
            return decoded;
        }
        key_length = (size_t)(equals - token);
        value_length = strlen(equals + 1);
        if (key_length == 0 || key_length >= sizeof(decoded.fields.items[0].key) ||
            value_length == 0 || value_length >= sizeof(decoded.fields.items[0].value)) {
            decoded.error = "ERR ARG";
            return decoded;
        }
        if (!(token[0] >= 'a' && token[0] <= 'z')) {
            decoded.error = "ERR SYNTAX";
            return decoded;
        }
        for (pos = 0; pos < key_length; ++pos) {
            char ch = token[pos];
            if (!((ch >= 'a' && ch <= 'z') || ascii_digit(ch) || ch == '_')) {
                decoded.error = "ERR SYNTAX";
                return decoded;
            }
        }
        if (decoded.fields.count >= FIELD_CAP) {
            decoded.error = "ERR ARG";
            return decoded;
        }
        for (pos = 0; pos < (size_t)decoded.fields.count; ++pos) {
            if (strncmp(decoded.fields.items[pos].key, token, key_length) == 0 &&
                decoded.fields.items[pos].key[key_length] == '\0') {
                decoded.error = "ERR SYNTAX";
                return decoded;
            }
        }
        memcpy(decoded.fields.items[decoded.fields.count].key, token, key_length);
        decoded.fields.items[decoded.fields.count].key[key_length] = '\0';
        memcpy(decoded.fields.items[decoded.fields.count].value, equals + 1, value_length);
        decoded.fields.items[decoded.fields.count].value[value_length] = '\0';
        ++decoded.fields.count;
    }
    decoded.ok = true;
    return decoded;
}

Field *fld_get(FieldSet *fields, const char *key) {
    int index;
    for (index = 0; index < fields->count; ++index) {
        if (strcmp(fields->items[index].key, key) == 0) {
            return &fields->items[index];
        }
    }
    return NULL;
}

const Field *fld_get_const(const FieldSet *fields, const char *key) {
    int index;
    for (index = 0; index < fields->count; ++index) {
        if (strcmp(fields->items[index].key, key) == 0) {
            return &fields->items[index];
        }
    }
    return NULL;
}
