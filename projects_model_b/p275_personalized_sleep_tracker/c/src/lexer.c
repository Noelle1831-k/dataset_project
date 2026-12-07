#include "common.h"

const char *st_code(StatusCode status) {
    switch (status) {
        case ST_OK: return "OK";
        case ST_SYNTAX: return "ERR SYNTAX";
        case ST_FIELD: return "ERR FIELD";
        case ST_RANGE: return "ERR RANGE";
        case ST_EXISTS: return "ERR EXISTS";
        case ST_NOT_FOUND: return "ERR NOT_FOUND";
        case ST_EMPTY: return "ERR EMPTY";
        case ST_ROLLBACK: return "ERR ROLLBACK";
        default: return "ERR UNKNOWN";
    }
}

bool lex_blank(const char *line) {
    for (const char *p = line; *p != '\0'; ++p) {
        if (!isspace((unsigned char)*p)) return false;
    }
    return true;
}

StatusCode lex_parse(const char *line, Parsed *out) {
    char buffer[256];
    size_t used = 0;
    memset(out, 0, sizeof(*out));
    while (isspace((unsigned char)*line)) ++line;
    while (*line != '\0' && !isspace((unsigned char)*line)) {
        if (used + 1 >= sizeof(out->command)) return ST_SYNTAX;
        out->command[used++] = (char)toupper((unsigned char)*line++);
    }
    if (used == 0) return ST_SYNTAX;
    while (*line != '\0') {
        size_t length;
        char *equal;
        while (isspace((unsigned char)*line)) ++line;
        if (*line == '\0') break;
        length = 0;
        while (*line != '\0' && !isspace((unsigned char)*line)) {
            if (length + 1 >= sizeof(buffer)) return ST_SYNTAX;
            buffer[length++] = *line++;
        }
        buffer[length] = '\0';
        equal = strchr(buffer, '=');
        if (equal == NULL || equal == buffer || equal[1] == '\0' ||
            strchr(equal + 1, '=') != NULL || out->npairs >= MAX_PAIRS) return ST_SYNTAX;
        *equal = '\0';
        for (char *key = buffer; *key != '\0'; ++key) {
            if (!isalnum((unsigned char)*key) && *key != '_') return ST_SYNTAX;
        }
        if (strlen(buffer) >= sizeof(out->pairs[0].key) ||
            strlen(equal + 1) >= sizeof(out->pairs[0].value)) return ST_RANGE;
        for (int i = 0; i < out->npairs; ++i) {
            if (strcmp(out->pairs[i].key, buffer) == 0) return ST_SYNTAX;
        }
        strcpy(out->pairs[out->npairs].key, buffer);
        strcpy(out->pairs[out->npairs].value, equal + 1);
        out->npairs += 1;
    }
    return ST_OK;
}

StatusCode lex_int(const char *text, int64_t *value) {
    int64_t result = 0;
    int length = 0;
    if (text == NULL || *text == '\0') return ST_RANGE;
    for (const char *p = text; *p != '\0'; ++p) {
        if (*p < '0' || *p > '9' || ++length > 12) return ST_RANGE;
        result = result * 10 + (*p - '0');
    }
    *value = result;
    return ST_OK;
}

StatusCode lex_range(const char *text, int64_t low, int64_t high, int64_t *value) {
    int64_t parsed;
    StatusCode status = lex_int(text, &parsed);
    if (status != ST_OK) return status;
    if (parsed < low || parsed > high) return ST_RANGE;
    *value = parsed;
    return ST_OK;
}

static Pair *pair_find(const Parsed *parsed, const char *key) {
    for (int i = 0; i < parsed->npairs; ++i) {
        if (strcmp(parsed->pairs[i].key, key) == 0) return (Pair *)&parsed->pairs[i];
    }
    return NULL;
}

StatusCode lex_require(const Parsed *parsed, const char *required[], int nreq,
                       const char *allowed[], int nallow) {
    for (int i = 0; i < parsed->npairs; ++i) {
        bool known = false;
        for (int j = 0; j < nallow; ++j) {
            if (strcmp(parsed->pairs[i].key, allowed[j]) == 0) known = true;
        }
        if (!known) return ST_FIELD;
    }
    for (int i = 0; i < nreq; ++i) {
        if (pair_find(parsed, required[i]) == NULL) return ST_SYNTAX;
    }
    return ST_OK;
}

StatusCode lex_user(const char *text, char out[17]) {
    size_t length = strlen(text);
    if (length == 0 || length > 16) return ST_RANGE;
    for (size_t i = 0; i < length; ++i) {
        if (!isalnum((unsigned char)text[i]) && text[i] != '_') return ST_RANGE;
    }
    strcpy(out, text);
    return ST_OK;
}

Pair *lex_pair(const Parsed *parsed, const char *key) {
    return pair_find(parsed, key);
}
