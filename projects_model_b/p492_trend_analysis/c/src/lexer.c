#include "common.h"

StatusCode lex_tokenize(const char *line, Tokens *tokens) {
    int index = 0;
    tokens->count = 0;
    while (line[index] != '\0') {
        while (line[index] != '\0' && isspace((unsigned char)line[index])) {
            ++index;
        }
        if (line[index] == '\0') {
            break;
        }
        const int start = index;
        while (line[index] != '\0' && !isspace((unsigned char)line[index])) {
            ++index;
        }
        const int length = index - start;
        if (length >= TOKEN_CAP || tokens->count >= MAX_TOKENS) {
            return ST_BAD_ARG;
        }
        memcpy(tokens->items[tokens->count], line + start, (size_t)length);
        tokens->items[tokens->count][length] = '\0';
        ++tokens->count;
    }
    return ST_OK;
}

StatusCode lex_parse_pairs(const Tokens *tokens, int start,
                           const char *const *allowed, int allowed_count,
                           Pairs *pairs) {
    pairs->count = 0;
    for (int index = start; index < tokens->count; ++index) {
        const char *token = tokens->items[index];
        const char *equals = strchr(token, '=');
        if (equals == NULL) {
            return ST_SYNTAX;
        }
        const int key_length = (int)(equals - token);
        const int value_length = (int)strlen(equals + 1);
        if (key_length <= 0 || key_length >= KEY_CAP || value_length <= 0
            || value_length >= VALUE_CAP || pairs->count >= MAX_PAIRS) {
            return ST_BAD_ARG;
        }
        char key[KEY_CAP];
        for (int pos = 0; pos < key_length; ++pos) {
            key[pos] = (char)tolower((unsigned char)token[pos]);
        }
        key[key_length] = '\0';
        bool known = false;
        for (int option = 0; option < allowed_count; ++option) {
            if (strcmp(key, allowed[option]) == 0) {
                known = true;
                break;
            }
        }
        if (!known || pairs_has(pairs, key)) {
            return ST_BAD_ARG;
        }
        memcpy(pairs->keys[pairs->count], key, (size_t)(key_length + 1));
        memcpy(pairs->values[pairs->count], equals + 1, (size_t)(value_length + 1));
        ++pairs->count;
    }
    return ST_OK;
}

const char *pairs_get(const Pairs *pairs, const char *key) {
    for (int index = 0; index < pairs->count; ++index) {
        if (strcmp(pairs->keys[index], key) == 0) {
            return pairs->values[index];
        }
    }
    return NULL;
}

bool pairs_has(const Pairs *pairs, const char *key) {
    return pairs_get(pairs, key) != NULL;
}

StatusCode lex_parse_int(const char *text, int64_t low, int64_t high, int64_t *out) {
    if (text == NULL || text[0] == '\0') {
        return ST_BAD_ARG;
    }
    int index = 0;
    const bool negative = text[0] == '-';
    if (negative) {
        index = 1;
    }
    if (text[index] == '\0') {
        return ST_BAD_ARG;
    }
    int64_t value = 0;
    for (; text[index] != '\0'; ++index) {
        if (text[index] < '0' || text[index] > '9') {
            return ST_BAD_ARG;
        }
        const int64_t digit = text[index] - '0';
        if (value > (INT64_MAX - digit) / 10) {
            return ST_RANGE;
        }
        value = value * 10 + digit;
    }
    if (negative) {
        value = -value;
    }
    if (value < low || value > high) {
        return ST_RANGE;
    }
    *out = value;
    return ST_OK;
}

StatusCode lex_parse_category(const char *text, char *out) {
    char lowered[CATEGORY_CAP];
    const size_t length = strlen(text);
    if (length >= CATEGORY_CAP) {
        return ST_BAD_ARG;
    }
    for (size_t index = 0; index < length; ++index) {
        lowered[index] = (char)tolower((unsigned char)text[index]);
    }
    lowered[length] = '\0';
    if (strcmp(lowered, "politics") != 0 && strcmp(lowered, "sports") != 0
        && strcmp(lowered, "entertainment") != 0 && strcmp(lowered, "technology") != 0
        && strcmp(lowered, "health") != 0 && strcmp(lowered, "business") != 0) {
        return ST_BAD_ARG;
    }
    memcpy(out, lowered, length + 1);
    return ST_OK;
}

const char *lex_error(StatusCode status) {
    switch (status) {
        case ST_SYNTAX: return "ERR SYNTAX";
        case ST_BAD_ARG: return "ERR ARG";
        case ST_RANGE: return "ERR RANGE";
        case ST_DUP: return "ERR DUP";
        case ST_FULL: return "ERR FULL";
        case ST_NOT_FOUND: return "ERR NOT_FOUND";
        case ST_EMPTY: return "ERR EMPTY";
        default: return "ERR SYNTAX";
    }
}

void lex_upper(char *text) {
    for (size_t index = 0; text[index] != '\0'; ++index) {
        text[index] = (char)toupper((unsigned char)text[index]);
    }
}
