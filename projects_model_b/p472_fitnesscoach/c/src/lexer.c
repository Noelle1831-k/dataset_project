#include "common.h"

const char *st_code(StatusCode code) {
    switch (code) {
    case ST_OK: return "OK";
    case ST_SYNTAX: return "SYNTAX";
    case ST_BAD_KEY: return "BAD_KEY";
    case ST_DUP_KEY: return "DUP_KEY";
    case ST_MISSING: return "MISSING";
    case ST_TOO_MANY: return "TOO_MANY";
    case ST_BAD_ARG: return "BAD_ARG";
    case ST_RANGE: return "RANGE";
    case ST_DUP: return "DUP";
    case ST_NOT_FOUND: return "NOT_FOUND";
    case ST_NOT_ELIGIBLE: return "NOT_ELIGIBLE";
    case ST_NO_EXERCISES: return "NO_EXERCISES";
    case ST_NO_HISTORY: return "NO_HISTORY";
    case ST_UNKNOWN_CMD: return "UNKNOWN_CMD";
    case ST_LIMIT: return "LIMIT";
    }
    return "BAD_ARG";
}

static bool lex_isspace(char ch) {
    return ch != '\0' && isspace((unsigned char)ch) != 0;
}

StatusCode lex_line(const char *text, Line *line) {
    const char *p = text;
    line->command[0] = '\0';
    line->ntokens = 0;
    while (*p != '\0' && lex_isspace(*p)) ++p;
    if (*p == '\0') return ST_OK;
    size_t clen = 0;
    while (p[clen] != '\0' && !lex_isspace(p[clen])) ++clen;
    if (clen >= sizeof(line->command)) return ST_UNKNOWN_CMD;
    memcpy(line->command, p, clen);
    line->command[clen] = '\0';
    p += clen;
    while (true) {
        while (*p != '\0' && lex_isspace(*p)) ++p;
        if (*p == '\0') break;
        const char *start = p;
        while (*p != '\0' && !lex_isspace(*p)) ++p;
        size_t raw_len = (size_t)(p - start);
        if (line->ntokens >= MAX_TOKENS) return ST_TOO_MANY;
        const char *eq = memchr(start, '=', raw_len);
        if (eq == NULL || memchr(eq + 1, '=', raw_len - (size_t)(eq + 1 - start)) != NULL) return ST_SYNTAX;
        size_t key_len = (size_t)(eq - start);
        size_t val_len = raw_len - key_len - 1;
        if (key_len == 0 || key_len >= sizeof(line->tokens[0].key)) return ST_BAD_KEY;
        if (val_len >= sizeof(line->tokens[0].value)) return ST_BAD_ARG;
        for (size_t i = 0; i < key_len; ++i) {
            if (!isalpha((unsigned char)start[i]) || !islower((unsigned char)start[i])) return ST_BAD_KEY;
        }
        if (val_len == 0) return ST_SYNTAX;
        Token *token = &line->tokens[line->ntokens];
        for (int i = 0; i < line->ntokens; ++i) {
            if (strlen(line->tokens[i].key) == key_len
                && memcmp(line->tokens[i].key, start, key_len) == 0) return ST_DUP_KEY;
        }
        memcpy(token->key, start, key_len);
        token->key[key_len] = '\0';
        memcpy(token->value, eq + 1, val_len);
        token->value[val_len] = '\0';
        line->ntokens += 1;
    }
    return ST_OK;
}

const char *lex_value(const Line *line, const char *key) {
    for (int i = 0; i < line->ntokens; ++i) {
        if (strcmp(line->tokens[i].key, key) == 0) return line->tokens[i].value;
    }
    return NULL;
}

static bool lex_word_in(const char *key, const char *list) {
    if (list == NULL) return false;
    size_t key_len = strlen(key);
    const char *p = list;
    while (*p != '\0') {
        while (*p == ' ') ++p;
        if (*p == '\0') break;
        const char *start = p;
        while (*p != '\0' && *p != ' ') ++p;
        if ((size_t)(p - start) == key_len && strncmp(start, key, key_len) == 0) return true;
    }
    return false;
}

StatusCode lex_require(const Line *line, const char *needed, const char *optional) {
    for (int i = 0; i < line->ntokens; ++i) {
        if (!lex_word_in(line->tokens[i].key, needed) && !lex_word_in(line->tokens[i].key, optional)) return ST_BAD_KEY;
    }
    const char *p = needed;
    while (p != NULL && *p != '\0') {
        while (*p == ' ') ++p;
        if (*p == '\0') break;
        const char *start = p;
        while (*p != '\0' && *p != ' ') ++p;
        char key[16];
        size_t len = (size_t)(p - start);
        if (len >= sizeof(key)) return ST_BAD_KEY;
        memcpy(key, start, len);
        key[len] = '\0';
        if (lex_value(line, key) == NULL) return ST_MISSING;
    }
    return ST_OK;
}

StatusCode lex_int(const Line *line, const char *key, int64_t low, int64_t high, int64_t *out) {
    const char *raw = lex_value(line, key);
    if (raw == NULL || *raw == '\0' || strlen(raw) > 9) return ST_BAD_ARG;
    for (size_t i = 0; raw[i] != '\0'; ++i) {
        if (!isdigit((unsigned char)raw[i])) return ST_BAD_ARG;
    }
    int64_t value = (int64_t)strtoll(raw, NULL, 10);
    if (value < low || value > high) return ST_RANGE;
    *out = value;
    return ST_OK;
}

StatusCode lex_id(const Line *line, const char *key, char *out, size_t cap) {
    const char *raw = lex_value(line, key);
    if (raw == NULL || *raw == '\0' || strlen(raw) > 12 || strlen(raw) >= cap) return ST_BAD_ARG;
    for (size_t i = 0; raw[i] != '\0'; ++i) {
        if (!isalnum((unsigned char)raw[i])) return ST_BAD_ARG;
    }
    strcpy(out, raw);
    return ST_OK;
}

StatusCode lex_enum(const Line *line, const char *key, const char *const names[], int count, int *out) {
    const char *raw = lex_value(line, key);
    if (raw == NULL) return ST_MISSING;
    for (int i = 0; i < count; ++i) {
        if (strcmp(raw, names[i]) == 0) {
            *out = i;
            return ST_OK;
        }
    }
    return ST_BAD_ARG;
}
