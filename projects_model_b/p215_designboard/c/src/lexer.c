#include "common.h"

static const char *skip_space(const char *p) {
    while (*p != '\0' && isspace((unsigned char)*p)) {
        p += 1;
    }
    return p;
}

const char *lex_status_name(StatusCode code) {
    switch (code) {
        case ST_OK: return "OK";
        case ST_BAD_ARG: return "BAD_ARG";
        case ST_BAD_NUM: return "BAD_NUM";
        case ST_SYNTAX: return "SYNTAX";
        case ST_UNKNOWN_CMD: return "UNKNOWN_CMD";
        case ST_DUP_ID: return "DUP_ID";
        case ST_NOT_FOUND: return "NOT_FOUND";
        case ST_DUP_EDGE: return "DUP_EDGE";
        case ST_EMPTY: return "EMPTY";
        default: return "INTERNAL";
    }
}

StatusCode lex_tokenize(const char *line, Command *out) {
    memset(out, 0, sizeof(*out));
    const char *begin = skip_space(line);
    const char *end = line + strlen(line);
    while (end > begin && isspace((unsigned char)end[-1])) {
        end -= 1;
    }
    if (begin >= end) {
        return ST_OK;
    }
    if ((size_t)(end - begin) > MAX_LINE_TEXT) {
        return ST_SYNTAX;
    }
    const char *p = begin;
    size_t cmd_len = 0;
    while (p < end && !isspace((unsigned char)*p)) {
        const char ch = (char)toupper((unsigned char)*p);
        if (ch < 'A' || ch > 'Z' || cmd_len >= CMD_CAP - 1) {
            return ST_SYNTAX;
        }
        out->cmd[cmd_len] = ch;
        cmd_len += 1;
        p += 1;
    }
    out->cmd[cmd_len] = '\0';
    while (p < end) {
        p = skip_space(p);
        if (p >= end) {
            break;
        }
        const char *token = p;
        while (p < end && !isspace((unsigned char)*p)) {
            p += 1;
        }
        const size_t token_len = (size_t)(p - token);
        const char *eq = memchr(token, '=', token_len);
        if (eq == NULL || eq == token || eq == token + token_len - 1) {
            return ST_SYNTAX;
        }
        const size_t key_len = (size_t)(eq - token);
        const size_t value_len = token_len - key_len - 1;
        if (key_len >= KEY_CAP || value_len > 64) {
            return ST_SYNTAX;
        }
        if (out->pair_count >= MAX_PAIRS) {
            return ST_SYNTAX;
        }
        for (int index = 0; index < out->pair_count; ++index) {
            if (strlen(out->pairs[index].key) == key_len &&
                memcmp(out->pairs[index].key, token, key_len) == 0) {
                return ST_SYNTAX;
            }
        }
        Pair *pair = &out->pairs[out->pair_count];
        memcpy(pair->key, token, key_len);
        pair->key[key_len] = '\0';
        memcpy(pair->value, token + key_len + 1, value_len);
        pair->value[value_len] = '\0';
        out->pair_count += 1;
    }
    return ST_OK;
}

bool lex_has(const Command *cmd, const char *key) {
    for (int index = 0; index < cmd->pair_count; ++index) {
        if (strcmp(cmd->pairs[index].key, key) == 0) {
            return true;
        }
    }
    return false;
}

const char *lex_value(const Command *cmd, const char *key) {
    for (int index = 0; index < cmd->pair_count; ++index) {
        if (strcmp(cmd->pairs[index].key, key) == 0) {
            return cmd->pairs[index].value;
        }
    }
    return NULL;
}

StatusCode lex_require(const Command *cmd, const char *key, const char **value) {
    const char *found = lex_value(cmd, key);
    if (found == NULL) {
        return ST_BAD_ARG;
    }
    *value = found;
    return ST_OK;
}

StatusCode lex_int(const char *text, int64_t lo, int64_t hi, int64_t *out) {
    const char *body = text;
    int sign = 1;
    if (*body == '+' || *body == '-') {
        if (*body == '-') {
            sign = -1;
        }
        body += 1;
    }
    const size_t len = strlen(body);
    if (len == 0 || len > 9) {
        return ST_BAD_NUM;
    }
    int64_t value = 0;
    for (size_t index = 0; index < len; ++index) {
        if (body[index] < '0' || body[index] > '9') {
            return ST_BAD_NUM;
        }
        value = value * 10 + (body[index] - '0');
    }
    value *= sign;
    if (value < lo || value > hi) {
        return ST_BAD_NUM;
    }
    *out = value;
    return ST_OK;
}

StatusCode lex_ints(const char *text, int count, int64_t *out) {
    const char *p = text;
    int seen = 0;
    while (true) {
        const char *comma = strchr(p, ',');
        const size_t len = comma == NULL ? strlen(p) : (size_t)(comma - p);
        if (len == 0 || len >= VALUE_CAP) {
            return ST_BAD_ARG;
        }
        char part[VALUE_CAP];
        memcpy(part, p, len);
        part[len] = '\0';
        int64_t value = 0;
        const StatusCode status = lex_int(part, -100000, 100000, &value);
        if (status != ST_OK) {
            return status;
        }
        if (seen >= count) {
            return ST_BAD_ARG;
        }
        out[seen] = value;
        seen += 1;
        if (comma == NULL) {
            break;
        }
        p = comma + 1;
    }
    return seen == count ? ST_OK : ST_BAD_ARG;
}

static bool ascii_alnum(char ch) {
    return (ch >= '0' && ch <= '9') || (ch >= 'A' && ch <= 'Z') ||
           (ch >= 'a' && ch <= 'z');
}

StatusCode lex_id(const char *text, char out[ID_CAP]) {
    const size_t len = strlen(text);
    if (len < 1 || len > 16) {
        return ST_BAD_ARG;
    }
    for (size_t index = 0; index < len; ++index) {
        const char ch = text[index];
        if (!ascii_alnum(ch) && ch != '_' && ch != '-') {
            return ST_BAD_ARG;
        }
    }
    memcpy(out, text, len);
    out[len] = '\0';
    return ST_OK;
}

StatusCode lex_note(const char *text, char out[NOTE_CAP]) {
    const size_t len = strlen(text);
    if (len < 1 || len > 40) {
        return ST_BAD_ARG;
    }
    for (size_t index = 0; index < len; ++index) {
        const char ch = text[index];
        if (!ascii_alnum(ch) && ch != '_' && ch != '-' && ch != '.') {
            return ST_BAD_ARG;
        }
    }
    memcpy(out, text, len);
    out[len] = '\0';
    return ST_OK;
}

StatusCode lex_enum(const char *text, const char *const *allowed, int count,
                    char *out, size_t cap) {
    for (int index = 0; index < count; ++index) {
        if (strcmp(text, allowed[index]) == 0) {
            const size_t len = strlen(text);
            if (len + 1 > cap) {
                return ST_BAD_ARG;
            }
            memcpy(out, text, len + 1);
            return ST_OK;
        }
    }
    return ST_BAD_ARG;
}

StatusCode lex_reject_extra(const Command *cmd, const char *const *allowed, int count) {
    for (int index = 0; index < cmd->pair_count; ++index) {
        const char *key = cmd->pairs[index].key;
        bool known = false;
        for (int slot = 0; slot < count; ++slot) {
            if (strcmp(key, allowed[slot]) == 0) {
                known = true;
                break;
            }
        }
        if (!known) {
            return ST_BAD_ARG;
        }
    }
    return ST_OK;
}
