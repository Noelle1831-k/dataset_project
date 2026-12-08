#include "common.h"

const char *lex_status_code(StatusCode status) {
    switch (status) {
        case ST_OK:
            return "OK";
        case ST_SYNTAX:
            return "SYNTAX";
        case ST_BAD_ARG:
            return "BAD_ARG";
        case ST_BAD_VALUE:
            return "BAD_VALUE";
        case ST_DUPLICATE:
            return "DUPLICATE";
        case ST_NOT_FOUND:
            return "NOT_FOUND";
        case ST_TOO_MANY:
            return "TOO_MANY";
        case ST_PARTY_SIZE:
            return "PARTY_SIZE";
        case ST_EMPTY:
            return "JOURNAL_EMPTY";
        case ST_UNKNOWN:
            return "UNKNOWN_COMMAND";
    }
    return "BAD_ARG";
}

int lex_tokenize(const char *raw, char tokens[][LEX_TOKEN_MAX], int max_tokens) {
    int count = 0;
    const char *cursor = raw;
    while (*cursor != '\0') {
        while (*cursor != '\0' && isspace((unsigned char)*cursor) != 0) {
            cursor++;
        }
        if (*cursor == '\0') {
            break;
        }
        if (count >= max_tokens) {
            break;
        }
        size_t length = 0;
        while (*cursor != '\0' && isspace((unsigned char)*cursor) == 0) {
            if (length + 1 < LEX_TOKEN_MAX) {
                tokens[count][length] = *cursor;
                length++;
            }
            cursor++;
        }
        tokens[count][length] = '\0';
        count++;
    }
    return count;
}

bool lex_valid_id(const char *text) {
    size_t length = strlen(text);
    if (length == 0 || length > MAX_ID_LEN) {
        return false;
    }
    for (size_t index = 0; index < length; index++) {
        unsigned char code = (unsigned char)text[index];
        if (code > 127) {
            return false;
        }
        if (isalnum(code) == 0 && text[index] != '_') {
            return false;
        }
    }
    return true;
}

bool lex_decode_int(const char *text, int64_t low, int64_t high, int64_t *value) {
    if (text == NULL || *text == '\0') {
        return false;
    }
    const char *body = text;
    bool negative = false;
    if (*body == '-') {
        negative = true;
        body++;
    }
    size_t length = strlen(body);
    if (length == 0 || length > 4) {
        return false;
    }
    for (size_t index = 0; index < length; index++) {
        if (body[index] < '0' || body[index] > '9') {
            return false;
        }
    }
    if (length > 1 && body[0] == '0') {
        return false;
    }
    int64_t parsed = 0;
    for (size_t index = 0; index < length; index++) {
        parsed = parsed * 10 + (body[index] - '0');
    }
    if (negative) {
        if (!(length == 1 && body[0] == '0') && low >= 0) {
            return false;
        }
        parsed = -parsed;
    }
    if (parsed < low || parsed > high) {
        return false;
    }
    *value = parsed;
    return true;
}

const char *lex_pair_value(const PairSet *pairs, const char *key) {
    for (int index = 0; index < pairs->count; index++) {
        if (strcmp(pairs->keys[index], key) == 0) {
            return pairs->values[index];
        }
    }
    return NULL;
}

bool lex_has_key(const PairSet *pairs, const char *key) {
    return lex_pair_value(pairs, key) != NULL;
}

StatusCode lex_parse_pairs(char tokens[][LEX_TOKEN_MAX], int count,
                           const char *const *allowed, int allowed_count, PairSet *pairs) {
    pairs->count = 0;
    for (int index = 0; index < count; index++) {
        char *equals = strchr(tokens[index], '=');
        if (equals == NULL) {
            return ST_SYNTAX;
        }
        *equals = '\0';
        char *key = tokens[index];
        char *value = equals + 1;
        if (*key == '\0' || *value == '\0') {
            return ST_SYNTAX;
        }
        for (char *cursor = key; *cursor != '\0'; cursor++) {
            *cursor = (char)tolower((unsigned char)*cursor);
        }
        bool known = false;
        for (int slot = 0; slot < allowed_count; slot++) {
            if (strcmp(key, allowed[slot]) == 0) {
                known = true;
                break;
            }
        }
        if (!known) {
            return ST_BAD_ARG;
        }
        if (strlen(key) >= MAX_KEY_LEN || strlen(value) >= MAX_VALUE_LEN) {
            return ST_BAD_ARG;
        }
        if (lex_has_key(pairs, key) || pairs->count >= MAX_PAIRS) {
            return ST_BAD_ARG;
        }
        snprintf(pairs->keys[pairs->count], MAX_KEY_LEN, "%s", key);
        snprintf(pairs->values[pairs->count], MAX_VALUE_LEN, "%s", value);
        pairs->count++;
    }
    return ST_OK;
}
