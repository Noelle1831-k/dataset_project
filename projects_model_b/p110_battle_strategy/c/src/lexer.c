#include "common.h"

int lex_split(const char *line, char tokens[][MAX_TOKEN_LEN + 1], int max_tokens) {
    int count = 0;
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
        size_t length = (size_t)(cursor - start);
        if (count >= max_tokens || length > MAX_TOKEN_LEN) {
            return -1;
        }
        memcpy(tokens[count], start, length);
        tokens[count][length] = '\0';
        count++;
    }
    return count;
}

bool lex_is_int(const char *text) {
    if (text == NULL || *text == '\0') {
        return false;
    }
    size_t start = text[0] == '-' ? 1 : 0;
    if (text[start] == '\0') {
        return false;
    }
    if (text[start + 1] != '\0' && text[start] == '0') {
        return false;
    }
    for (size_t i = start; text[i] != '\0'; i++) {
        if (text[i] < '0' || text[i] > '9') {
            return false;
        }
    }
    return true;
}

int64_t lex_int(const char *text, int64_t low, int64_t high, ErrorCode *err) {
    *err = ERR_NONE;
    if (!lex_is_int(text)) {
        *err = ERR_TYPE;
        return 0;
    }
    int64_t value = (int64_t)strtoll(text, NULL, 10);
    if (value < low || value > high) {
        *err = ERR_RANGE;
        return 0;
    }
    return value;
}

int lex_enum_index(const char *text, const char *const *allowed, int count, ErrorCode *err) {
    *err = ERR_NONE;
    for (int i = 0; i < count; i++) {
        if (strcmp(allowed[i], text) == 0) {
            return i;
        }
    }
    *err = ERR_ARG;
    return -1;
}

const char *lex_field(const FieldList *fields, const char *key) {
    for (int i = 0; i < fields->count; i++) {
        if (strcmp(fields->items[i].key, key) == 0) {
            return fields->items[i].value;
        }
    }
    return NULL;
}

ErrorCode lex_fields(char tokens[][MAX_TOKEN_LEN + 1], int count,
                     const char *const *allowed, int allowed_count, FieldList *out) {
    out->count = 0;
    if (count > allowed_count) {
        return ERR_SYNTAX;
    }
    for (int i = 0; i < count; i++) {
        const char *token = tokens[i];
        const char *equal = strchr(token, '=');
        if (equal == NULL) {
            return ERR_SYNTAX;
        }
        size_t key_len = (size_t)(equal - token);
        if (key_len == 0 || key_len >= sizeof(out->items[0].key) || *(equal + 1) == '\0') {
            return ERR_SYNTAX;
        }
        char key[16];
        memcpy(key, token, key_len);
        key[key_len] = '\0';
        bool known = false;
        for (int k = 0; k < allowed_count; k++) {
            if (strcmp(allowed[k], key) == 0) {
                known = true;
                break;
            }
        }
        if (!known) {
            return ERR_SYNTAX;
        }
        for (int k = 0; k < out->count; k++) {
            if (strcmp(out->items[k].key, key) == 0) {
                return ERR_SYNTAX;
            }
        }
        strcpy(out->items[out->count].key, key);
        strcpy(out->items[out->count].value, equal + 1);
        out->count++;
    }
    return ERR_NONE;
}
