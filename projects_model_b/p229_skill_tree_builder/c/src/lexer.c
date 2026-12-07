#include "common.h"

int lex_split(const char *line, TokenList *tokens) {
    tokens->count = 0;
    const char *p = line;
    while (*p != '\0') {
        while (*p != '\0' && isspace((unsigned char)*p)) {
            p++;
        }
        if (*p == '\0') {
            break;
        }
        int index = tokens->count;
        size_t used = 0;
        while (*p != '\0' && !isspace((unsigned char)*p)) {
            if (index < MAX_TOKENS && used + 1 < TOKEN_MAX) {
                tokens->items[index][used] = *p;
                used++;
            }
            p++;
        }
        if (index < MAX_TOKENS) {
            tokens->items[index][used] = '\0';
        }
        tokens->count++;
    }
    return tokens->count;
}

StatusCode lex_parse_i64(const char *token, int64_t low, int64_t high, int64_t *value) {
    if (token == NULL || token[0] == '\0') {
        return ST_RANGE;
    }
    bool negative = token[0] == '-';
    const char *body = negative ? token + 1 : token;
    if (body[0] == '\0') {
        return ST_RANGE;
    }
    int64_t total = 0;
    const char *p = body;
    while (*p != '\0') {
        if (*p < '0' || *p > '9') {
            return ST_RANGE;
        }
        total = total * 10 + (*p - '0');
        if (total > high + 1) {
            return ST_RANGE;
        }
        p++;
    }
    if (negative) {
        if (strcmp(body, "0") == 0 || total == 0) {
            return ST_RANGE;
        }
        total = -total;
    }
    if (total < low || total > high) {
        return ST_RANGE;
    }
    *value = total;
    return ST_OK;
}

StatusCode lex_parse_id(const char *token, char out[ID_MAX]) {
    size_t length = strlen(token);
    if (length == 0 || length >= ID_MAX) {
        return ST_SYNTAX;
    }
    for (size_t i = 0; i < length; i++) {
        char ch = token[i];
        bool ok = (ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z') ||
                  (ch >= '0' && ch <= '9') || ch == '_';
        if (!ok) {
            return ST_SYNTAX;
        }
    }
    snprintf(out, ID_MAX, "%s", token);
    return ST_OK;
}

StatusCode lex_parse_state(const char *token, char out[STATE_MAX]) {
    if (strcmp(token, "learned") == 0 || strcmp(token, "maxed") == 0 ||
        strcmp(token, "locked") == 0 || strcmp(token, "available") == 0 ||
        strcmp(token, "all") == 0) {
        snprintf(out, STATE_MAX, "%s", token);
        return ST_OK;
    }
    return ST_SYNTAX;
}

int lex_decode_pair(const char *token, const char *key, char out[ID_MAX]) {
    size_t length = strlen(key);
    if (strncmp(token, key, length) != 0 || token[length] != '=') {
        return 0;
    }
    snprintf(out, ID_MAX, "%s", token + length + 1);
    return 1;
}

const char *status_text(StatusCode status) {
    switch (status) {
        case ST_SYNTAX: return "E_SYNTAX";
        case ST_RANGE: return "E_RANGE";
        case ST_STATE: return "E_STATE";
        case ST_DUP: return "E_DUP";
        case ST_NOT_FOUND: return "E_NOT_FOUND";
        case ST_PREREQ: return "E_PREREQ";
        case ST_BUDGET: return "E_BUDGET";
        case ST_RANK: return "E_RANK";
        case ST_DEPENDENT: return "E_DEPENDENT";
        case ST_COMMAND: return "E_COMMAND";
        case ST_OK: return "OK";
    }
    return "E_SYNTAX";
}
