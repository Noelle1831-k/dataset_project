#include "common.h"

void lex_set_error(const char **err, const char *code) {
    if (err != NULL) {
        *err = code;
    }
}

int lex_tokenize(char *line, TokenList *out) {
    const char *delimiters = " \t\r\n";
    char *token = strtok(line, delimiters);
    out->count = 0;
    while (token != NULL) {
        if (out->count >= LEX_MAX_TOKENS || strlen(token) >= LEX_TOKEN_SIZE) {
            return -1;
        }
        strcpy(out->items[out->count], token);
        out->count += 1;
        token = strtok(NULL, delimiters);
    }
    return out->count;
}

void lex_upper_copy(const char *source, char *target, size_t target_size) {
    size_t index = 0;
    if (target_size == 0) {
        return;
    }
    while (source[index] != '\0' && index + 1 < target_size) {
        target[index] = (char)toupper((unsigned char)source[index]);
        index += 1;
    }
    target[index] = '\0';
}

void lex_lower_copy(const char *source, char *target, size_t target_size) {
    size_t index = 0;
    if (target_size == 0) {
        return;
    }
    while (source[index] != '\0' && index + 1 < target_size) {
        target[index] = (char)tolower((unsigned char)source[index]);
        index += 1;
    }
    target[index] = '\0';
}

StatusCode lex_parse_int(const char *text, int64_t *value) {
    size_t index = 0;
    bool negative = false;
    if (text == NULL || text[0] == '\0') {
        return ST_BAD_ARG;
    }
    if (text[0] == '+' || text[0] == '-') {
        negative = text[0] == '-';
        index = 1;
    }
    if (text[index] == '\0') {
        return ST_BAD_ARG;
    }
    uint64_t magnitude = 0;
    const uint64_t ceiling = UINT64_C(9223372036854775807);
    while (text[index] != '\0') {
        char ch = text[index];
        if (ch < '0' || ch > '9') {
            return ST_BAD_ARG;
        }
        uint64_t digit = (uint64_t)(ch - '0');
        if (magnitude > (ceiling - digit) / 10U) {
            return ST_BAD_ARG;
        }
        magnitude = magnitude * 10U + digit;
        index += 1;
    }
    int64_t signed_value = (int64_t)magnitude;
    *value = negative ? -signed_value : signed_value;
    return ST_OK;
}

StatusCode lex_parse_range(const char *text, int64_t lower, int64_t upper,
                           int64_t *value) {
    StatusCode status = lex_parse_int(text, value);
    if (status != ST_OK || *value < lower || *value > upper) {
        return ST_BAD_ARG;
    }
    return ST_OK;
}

StatusCode lex_parse_pairs(const TokenList *tokens, int start,
                           const char *const *allowed, int allowed_count,
                           PairList *out, const char **err) {
    out->count = 0;
    for (int index = start; index < tokens->count; ++index) {
        const char *token = tokens->items[index];
        char *split = strchr(token, '=');
        if (split == NULL || split == token || split[1] == '\0') {
            lex_set_error(err, "SYNTAX");
            return ST_BAD_ARG;
        }
        char key[LEX_KEY_SIZE];
        char raw_key[LEX_KEY_SIZE];
        char value[LEX_TOKEN_SIZE];
        if ((size_t)(split - token) >= sizeof(key) || strlen(split + 1) >= sizeof(value)) {
            lex_set_error(err, "BAD_ARG");
            return ST_BAD_ARG;
        }
        memcpy(raw_key, token, (size_t)(split - token));
        raw_key[split - token] = '\0';
        lex_lower_copy(raw_key, key, sizeof(key));
        strcpy(value, split + 1);
        bool accepted = false;
        for (int slot = 0; slot < allowed_count; ++slot) {
            if (strcmp(key, allowed[slot]) == 0) {
                accepted = true;
                break;
            }
        }
        if (!accepted || out->count >= LEX_MAX_PAIRS) {
            lex_set_error(err, "KEY");
            return ST_BAD_ARG;
        }
        for (int slot = 0; slot < out->count; ++slot) {
            if (strcmp(out->items[slot].key, key) == 0) {
                lex_set_error(err, "KEY");
                return ST_BAD_ARG;
            }
        }
        strcpy(out->items[out->count].key, key);
        strcpy(out->items[out->count].value, value);
        out->count += 1;
    }
    return ST_OK;
}

const char *lex_pair_value(const PairList *pairs, const char *key) {
    for (int index = 0; index < pairs->count; ++index) {
        if (strcmp(pairs->items[index].key, key) == 0) {
            return pairs->items[index].value;
        }
    }
    return NULL;
}
