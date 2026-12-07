#include "common.h"

static bool key_allowed(const char *key, const char *allowed[], int allowedCount) {
    int i;
    for (i = 0; i < allowedCount; i++) {
        if (strcmp(allowed[i], key) == 0) {
            return true;
        }
    }
    return false;
}

bool lex_split(const char *raw, LexLine *line) {
    char parts[LEX_MAX_TOKENS + 1][LEX_TOKEN_CAP];
    int nparts = 0;
    size_t i = 0;
    size_t len;
    line->count = 0;
    line->word[0] = '\0';
    if (raw == NULL) {
        return false;
    }
    len = strlen(raw);
    while (i < len) {
        size_t start;
        size_t span;
        while (i < len && isspace((unsigned char)raw[i])) {
            i++;
        }
        if (i >= len) {
            break;
        }
        start = i;
        while (i < len && !isspace((unsigned char)raw[i])) {
            i++;
        }
        span = i - start;
        if (nparts > LEX_MAX_TOKENS || span >= LEX_TOKEN_CAP) {
            return false;
        }
        memcpy(parts[nparts], raw + start, span);
        parts[nparts][span] = '\0';
        nparts++;
    }
    if (nparts == 0) {
        return false;
    }
    strncpy(line->word, parts[0], MODE_CAP - 1);
    line->word[MODE_CAP - 1] = '\0';
    for (i = 0; line->word[i] != '\0'; i++) {
        line->word[i] = (char)toupper((unsigned char)line->word[i]);
    }
    for (i = 1; (int)i < nparts; i++) {
        strncpy(line->tokens[i - 1], parts[i], LEX_TOKEN_CAP - 1);
        line->tokens[i - 1][LEX_TOKEN_CAP - 1] = '\0';
        line->count++;
    }
    return true;
}

const char *lex_find(const LexFields *fields, const char *key) {
    int i;
    for (i = 0; i < fields->count; i++) {
        if (strcmp(fields->keys[i], key) == 0) {
            return fields->values[i];
        }
    }
    return NULL;
}

bool lex_pairs(const LexLine *line, const char *allowed[], int allowedCount,
               LexFields *fields, const char **code) {
    int t;
    fields->count = 0;
    for (t = 0; t < line->count; t++) {
        const char *token = line->tokens[t];
        const char *eq = strchr(token, '=');
        char key[LEX_KEY_CAP];
        size_t klen;
        size_t k;
        if (eq == NULL || eq == token || eq[1] == '\0') {
            *code = "SYNTAX";
            return false;
        }
        klen = (size_t)(eq - token);
        if (klen == 0 || klen >= LEX_KEY_CAP || strlen(eq + 1) >= LEX_VALUE_CAP) {
            *code = "SYNTAX";
            return false;
        }
        if (!isalpha((unsigned char)token[0])) {
            *code = "SYNTAX";
            return false;
        }
        for (k = 1; k < klen; k++) {
            unsigned char c = (unsigned char)token[k];
            if (!isalnum(c) && c != (unsigned char)'_') {
                *code = "SYNTAX";
                return false;
            }
        }
        for (k = 0; k < klen; k++) {
            key[k] = (char)tolower((unsigned char)token[k]);
        }
        key[klen] = '\0';
        if (!key_allowed(key, allowed, allowedCount)) {
            *code = "UNKNOWN";
            return false;
        }
        if (lex_find(fields, key) != NULL) {
            *code = "DUP";
            return false;
        }
        if (fields->count >= LEX_MAX_FIELDS) {
            *code = "SYNTAX";
            return false;
        }
        strncpy(fields->keys[fields->count], key, LEX_KEY_CAP - 1);
        fields->keys[fields->count][LEX_KEY_CAP - 1] = '\0';
        strncpy(fields->values[fields->count], eq + 1, LEX_VALUE_CAP - 1);
        fields->values[fields->count][LEX_VALUE_CAP - 1] = '\0';
        fields->count++;
    }
    return true;
}

bool lex_int(const LexFields *fields, const char *key, int64_t low, int64_t high,
             int64_t *out, const char **code) {
    const char *token = lex_find(fields, key);
    size_t len;
    size_t i;
    int64_t value = 0;
    if (token == NULL) {
        *code = "ARG";
        return false;
    }
    len = strlen(token);
    if (len == 0 || len > 9) {
        *code = "ARG";
        return false;
    }
    for (i = 0; i < len; i++) {
        if (!isdigit((unsigned char)token[i])) {
            *code = "ARG";
            return false;
        }
        value = value * 10 + (token[i] - '0');
    }
    if (value < low || value > high) {
        *code = "RANGE";
        return false;
    }
    *out = value;
    return true;
}

bool lex_team(const LexFields *fields, const char *key, char *out, size_t cap,
              const char **code) {
    const char *token = lex_find(fields, key);
    size_t len;
    size_t i;
    if (token == NULL) {
        *code = "ARG";
        return false;
    }
    len = strlen(token);
    if (len == 0 || len > 16) {
        *code = "ARG";
        return false;
    }
    for (i = 0; i < len; i++) {
        unsigned char c = (unsigned char)token[i];
        if (!((c >= 'a' && c <= 'z') || (c >= '0' && c <= '9'))) {
            *code = "ARG";
            return false;
        }
    }
    if (len >= cap) {
        *code = "ARG";
        return false;
    }
    memcpy(out, token, len);
    out[len] = '\0';
    return true;
}

bool lex_choice(const LexFields *fields, const char *key, const char *choices[],
                int choiceCount, char *out, size_t cap, const char **code) {
    const char *token = lex_find(fields, key);
    char upper[LEX_VALUE_CAP];
    size_t len;
    size_t i;
    int c;
    if (token == NULL) {
        *code = "ARG";
        return false;
    }
    len = strlen(token);
    if (len >= cap || len >= LEX_VALUE_CAP) {
        *code = "ARG";
        return false;
    }
    for (i = 0; i < len; i++) {
        upper[i] = (char)toupper((unsigned char)token[i]);
    }
    upper[len] = '\0';
    for (c = 0; c < choiceCount; c++) {
        if (strcmp(choices[c], upper) == 0) {
            memcpy(out, upper, len + 1);
            return true;
        }
    }
    *code = "ARG";
    return false;
}
