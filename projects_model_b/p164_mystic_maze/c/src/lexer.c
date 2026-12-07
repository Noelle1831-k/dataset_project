#include "common.h"

static bool ascii_letter(char ch) {
    return (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z');
}

static const char *const KNOWN_VERBS[] = {
    "REGISTER", "MOVE", "ENGAGE", "UPGRADE", "FILTER", "SCORE", "ROLLBACK", "EXIT", "QUIT"
};

StatusCode lex_tokenize(const char *line, Command *cmd) {
    const char *p = line;
    size_t vlen = 0;
    cmd->count = 0;
    cmd->verb[0] = '\0';
    if (strlen(line) > LINE_LIMIT) {
        return ST_SYNTAX;
    }
    while (*p != '\0' && isspace((unsigned char)*p)) {
        p++;
    }
    if (*p == '\0') {
        return ST_SYNTAX;
    }
    while (*p != '\0' && !isspace((unsigned char)*p)) {
        if (vlen >= sizeof(cmd->verb) - 1) {
            return ST_SYNTAX;
        }
        cmd->verb[vlen++] = (char)toupper((unsigned char)*p);
        p++;
    }
    cmd->verb[vlen] = '\0';
    while (*p != '\0') {
        Param *param;
        size_t klen = 0;
        size_t stored;
        while (*p != '\0' && isspace((unsigned char)*p)) {
            p++;
        }
        if (*p == '\0') {
            break;
        }
        if (cmd->count >= PARAM_MAX) {
            return ST_SYNTAX;
        }
        param = &cmd->params[cmd->count];
        while (*p != '\0' && *p != '=' && !isspace((unsigned char)*p)) {
            if (klen >= sizeof(param->key) - 1) {
                return ST_SYNTAX;
            }
            param->key[klen++] = (char)tolower((unsigned char)*p);
            p++;
        }
        param->key[klen] = '\0';
        if (klen == 0 || *p != '=') {
            return ST_SYNTAX;
        }
        p++;
        param->raw_len = 0;
        param->digits_only = 1;
        while (*p != '\0' && !isspace((unsigned char)*p)) {
            char ch = *p++;
            if (param->raw_len < sizeof(param->value) - 1) {
                param->value[param->raw_len] = ch;
            }
            if (ch < '0' || ch > '9') {
                param->digits_only = 0;
            }
            param->raw_len++;
        }
        stored = param->raw_len;
        if (stored > sizeof(param->value) - 1) {
            stored = sizeof(param->value) - 1;
        }
        param->value[stored] = '\0';
        if (param->raw_len == 0) {
            return ST_SYNTAX;
        }
        for (int i = 0; i < cmd->count; i++) {
            if (strcmp(cmd->params[i].key, param->key) == 0) {
                return ST_SYNTAX;
            }
        }
        cmd->count++;
    }
    return ST_OK;
}

const Param *lex_get(const Command *cmd, const char *key) {
    for (int i = 0; i < cmd->count; i++) {
        if (strcmp(cmd->params[i].key, key) == 0) {
            return &cmd->params[i];
        }
    }
    return NULL;
}

StatusCode lex_require(const Command *cmd, const char *const *keys, int nkeys) {
    for (int i = 0; i < nkeys; i++) {
        if (lex_get(cmd, keys[i]) == NULL) {
            return ST_SYNTAX;
        }
    }
    return ST_OK;
}

StatusCode lex_reject_extra(const Command *cmd, const char *const *keys, int nkeys) {
    for (int i = 0; i < cmd->count; i++) {
        bool allowed = false;
        for (int k = 0; k < nkeys; k++) {
            if (strcmp(cmd->params[i].key, keys[k]) == 0) {
                allowed = true;
                break;
            }
        }
        if (!allowed) {
            return ST_SYNTAX;
        }
    }
    return ST_OK;
}

StatusCode lex_parse_uint(const Param *param, int64_t low, int64_t high, int64_t *value) {
    long long parsed;
    if (param->raw_len == 0 || !param->digits_only) {
        return ST_BAD_ARG;
    }
    if (param->raw_len > 9) {
        return ST_RANGE;
    }
    parsed = strtoll(param->value, NULL, 10);
    if (parsed < low || parsed > high) {
        return ST_RANGE;
    }
    *value = (int64_t)parsed;
    return ST_OK;
}

StatusCode lex_parse_id(const Param *param, char *out, size_t cap) {
    if (param->raw_len < 1 || param->raw_len > ID_LIMIT || cap < ID_LIMIT + 1) {
        return ST_BAD_ARG;
    }
    for (size_t i = 0; i < param->raw_len; i++) {
        char ch = param->value[i];
        if (ch == '_' || ascii_letter(ch) || (ch >= '0' && ch <= '9')) {
            continue;
        }
        return ST_BAD_ARG;
    }
    memcpy(out, param->value, param->raw_len);
    out[param->raw_len] = '\0';
    return ST_OK;
}

bool lex_known_verb(const char *verb) {
    size_t total = sizeof(KNOWN_VERBS) / sizeof(KNOWN_VERBS[0]);
    for (size_t i = 0; i < total; i++) {
        if (strcmp(verb, KNOWN_VERBS[i]) == 0) {
            return true;
        }
    }
    return false;
}

const char *lex_code(StatusCode status) {
    switch (status) {
        case ST_SYNTAX: return "SYNTAX";
        case ST_BAD_ARG: return "BAD_ARG";
        case ST_RANGE: return "RANGE";
        case ST_DUP_ID: return "DUP_ID";
        case ST_NO_HERO: return "NO_HERO";
        case ST_HERO_FALLEN: return "HERO_FALLEN";
        case ST_WALL: return "WALL";
        case ST_INSUFFICIENT: return "INSUFFICIENT";
        case ST_NO_HISTORY: return "NO_HISTORY";
        default: return "SYNTAX";
    }
}
