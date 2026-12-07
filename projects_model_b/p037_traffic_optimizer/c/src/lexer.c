#include "common.h"

const char *status_name(StatusCode status) {
    switch (status) {
        case ST_OK: return "OK";
        case ST_BAD_ARG: return "ARG";
        case ST_NOT_FOUND: return "NOT_FOUND";
        case ST_EMPTY: return "EMPTY";
        case ST_SYNTAX: return "SYNTAX";
        case ST_EXISTS: return "EXISTS";
        case ST_NO_ROUTE: return "NO_ROUTE";
        case ST_NO_HISTORY: return "NO_HISTORY";
    }
    return "ARG";
}

void lex_upper(char *text) {
    for (size_t index = 0; text[index] != '\0'; ++index) {
        text[index] = (char)toupper((unsigned char)text[index]);
    }
}

void lex_split(char *line, TokenList *out) {
    char *token = strtok(line, " \t\r\n");
    out->count = 0;
    while (token != NULL && out->count < LEX_MAX_TOKENS) {
        snprintf(out->items[out->count], LEX_MAX_TOKEN, "%s", token);
        out->count += 1;
        token = strtok(NULL, " \t\r\n");
    }
}

StatusCode lex_parse_kv(const TokenList *tokens, const char *const *allowed, int allowed_count,
                        KeyValues *out) {
    out->count = 0;
    for (int index = 0; index < tokens->count; ++index) {
        const char *token = tokens->items[index];
        const char *equals = strchr(token, '=');
        if (equals == NULL) return ST_SYNTAX;
        size_t key_len = (size_t)(equals - token);
        if (key_len >= 32) return ST_BAD_ARG;
        char key[32];
        memcpy(key, token, key_len);
        key[key_len] = '\0';
        bool known = false;
        for (int pos = 0; pos < allowed_count; ++pos) {
            if (strcmp(key, allowed[pos]) == 0) known = true;
        }
        for (int pos = 0; pos < out->count; ++pos) {
            if (strcmp(key, out->keys[pos]) == 0) return ST_BAD_ARG;
        }
        if (!known || out->count >= LEX_MAX_TOKENS) return ST_BAD_ARG;
        snprintf(out->keys[out->count], sizeof(out->keys[0]), "%s", key);
        snprintf(out->values[out->count], sizeof(out->values[0]), "%s", equals + 1);
        out->count += 1;
    }
    return ST_OK;
}

const char *lex_kv_get(const KeyValues *kv, const char *key) {
    for (int index = 0; index < kv->count; ++index) {
        if (strcmp(kv->keys[index], key) == 0) return kv->values[index];
    }
    return NULL;
}

StatusCode lex_decode_id(const char *text, char out[ID_LEN]) {
    if (text == NULL) return ST_SYNTAX;
    size_t length = strlen(text);
    if (length == 0 || length >= ID_LEN) return ST_SYNTAX;
    for (size_t index = 0; index < length; ++index) {
        if (!isalnum((unsigned char)text[index]) && text[index] != '_' && text[index] != '-') {
            return ST_SYNTAX;
        }
    }
    memcpy(out, text, length + 1);
    return ST_OK;
}

StatusCode lex_decode_int(const char *text, int64_t low, int64_t high, int64_t *out) {
    if (text == NULL || *text == '\0') return ST_SYNTAX;
    size_t index = text[0] == '-' ? 1 : 0;
    if (text[index] == '\0') return ST_SYNTAX;
    for (; text[index] != '\0'; ++index) {
        if (!isdigit((unsigned char)text[index])) return ST_SYNTAX;
    }
    int64_t value = strtoll(text, NULL, 10);
    if (value < low || value > high) return ST_BAD_ARG;
    *out = value;
    return ST_OK;
}

StatusCode lex_decode_mode(const char *text, TravelMode *out) {
    if (text == NULL) return ST_BAD_ARG;
    if (strcmp(text, "fastest") == 0) *out = MODE_FASTEST;
    else if (strcmp(text, "shortest") == 0) *out = MODE_SHORTEST;
    else if (strcmp(text, "balanced") == 0) *out = MODE_BALANCED;
    else return ST_BAD_ARG;
    return ST_OK;
}

const char *mode_name(TravelMode mode) {
    if (mode == MODE_SHORTEST) return "shortest";
    if (mode == MODE_BALANCED) return "balanced";
    return "fastest";
}
