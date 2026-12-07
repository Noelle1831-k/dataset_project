#include "common.h"

StatusCode st_error = ST_OK;

void st_set(StatusCode code) {
    st_error = code;
}

const char *st_name(StatusCode code) {
    switch (code) {
        case ST_BAD_ARG: return "ARG";
        case ST_NOT_FOUND: return "NOT_FOUND";
        case ST_EMPTY: return "EMPTY";
        case ST_RANGE: return "RANGE";
        case ST_LIMIT: return "LIMIT";
        default: return "SYNTAX";
    }
}

static StatusCode read_word(const char *line, size_t *cursor, char *out, size_t cap) {
    size_t len = 0;
    while (line[*cursor] != '\0' && !isspace((unsigned char)line[*cursor])) {
        if (len + 1 >= cap) return ST_SYNTAX;
        out[len++] = line[*cursor];
        *cursor += 1;
    }
    out[len] = '\0';
    return len == 0 ? ST_SYNTAX : ST_OK;
}

StatusCode lex_tokenize(const char *line, Token *out) {
    size_t cursor = 0;
    memset(out, 0, sizeof(Token));
    while (isspace((unsigned char)line[cursor])) cursor += 1;
    if (read_word(line, &cursor, out->verb, sizeof(out->verb)) != ST_OK) return ST_SYNTAX;
    for (size_t index = 0; out->verb[index] != '\0'; index += 1) {
        out->verb[index] = (char)toupper((unsigned char)out->verb[index]);
    }
    while (line[cursor] != '\0') {
        while (isspace((unsigned char)line[cursor])) cursor += 1;
        if (line[cursor] == '\0') break;
        if (out->count >= LEX_MAX_PAIRS) return ST_BAD_ARG;
        char raw[LEX_KEY + LEX_VALUE];
        if (read_word(line, &cursor, raw, sizeof(raw)) != ST_OK) return ST_SYNTAX;
        char *split = strchr(raw, '=');
        if (split == NULL || split == raw || split[1] == '\0') return ST_SYNTAX;
        if ((size_t)(split - raw) >= LEX_KEY || strlen(split + 1) >= LEX_VALUE) return ST_SYNTAX;
        LexPair *pair = &out->pairs[out->count];
        strcpy(pair->key, raw);
        pair->key[split - raw] = '\0';
        strcpy(pair->value, split + 1);
        for (int prior = 0; prior < out->count; prior += 1) {
            if (strcmp(out->pairs[prior].key, pair->key) == 0) return ST_BAD_ARG;
        }
        out->count += 1;
    }
    return ST_OK;
}

const char *lex_get(const Token *token, const char *key) {
    for (int index = 0; index < token->count; index += 1) {
        if (strcmp(token->pairs[index].key, key) == 0) return token->pairs[index].value;
    }
    return NULL;
}

StatusCode lex_require(const Token *token, const char *const *allowed,
                       int allowed_count, int needed) {
    for (int index = 0; index < token->count; index += 1) {
        bool known = false;
        for (int valid = 0; valid < allowed_count; valid += 1) {
            if (strcmp(token->pairs[index].key, allowed[valid]) == 0) known = true;
        }
        if (!known) return ST_BAD_ARG;
    }
    return token->count < needed ? ST_BAD_ARG : ST_OK;
}

StatusCode lex_parse_uint(const char *raw, int64_t low, int64_t high, int64_t *out) {
    if (raw == NULL || raw[0] == '\0') return ST_SYNTAX;
    for (size_t index = 0; raw[index] != '\0'; index += 1) {
        if (raw[index] < '0' || raw[index] > '9') return ST_SYNTAX;
    }
    if (strlen(raw) > 14) return ST_BAD_ARG;
    int64_t value = 0;
    for (size_t index = 0; raw[index] != '\0'; index += 1) {
        value = value * 10 + (raw[index] - '0');
    }
    if (value < low || value > high) return ST_BAD_ARG;
    *out = value;
    return ST_OK;
}

StatusCode lex_clean(const char *raw, size_t limit, char *out, size_t capacity) {
    if (raw == NULL || raw[0] == '\0' || strlen(raw) > limit || strlen(raw) + 1 > capacity) {
        return ST_BAD_ARG;
    }
    for (size_t index = 0; raw[index] != '\0'; index += 1) {
        unsigned char ch = (unsigned char)raw[index];
        if (!(isalnum(ch) || ch == '_' || ch == '-' || ch == '.')) return ST_BAD_ARG;
    }
    strcpy(out, raw);
    return ST_OK;
}

void lex_lower(char *text) {
    for (size_t index = 0; text[index] != '\0'; index += 1) {
        text[index] = (char)tolower((unsigned char)text[index]);
    }
}

bool lex_blank(const char *line) {
    for (size_t index = 0; line[index] != '\0'; index += 1) {
        if (!isspace((unsigned char)line[index])) return false;
    }
    return true;
}
