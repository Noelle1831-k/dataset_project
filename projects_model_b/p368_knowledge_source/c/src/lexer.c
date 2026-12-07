#include "common.h"

const char *st_name(StatusCode status) {
    switch (status) {
    case ST_OK: return "OK";
    case ST_SYNTAX: return "SYNTAX";
    case ST_BAD_ARG: return "ARG";
    case ST_DOMAIN: return "DOMAIN";
    case ST_DUPLICATE: return "DUPLICATE";
    case ST_NOT_FOUND: return "NOT_FOUND";
    case ST_ROLLBACK_RANGE: return "ROLLBACK_RANGE";
    }
    return "SYNTAX";
}

static bool token_char(char ch) {
    unsigned char byte = (unsigned char)ch;
    return isalnum(byte) || ch == '_' || ch == '-';
}

static bool token_shape(const char *value) {
    size_t length = strlen(value);
    size_t index = 0;
    if (length == 0) {
        return false;
    }
    for (index = 0; index < length; index += 1) {
        if (!token_char(value[index])) {
            return false;
        }
    }
    return true;
}

StatusCode lex_parse(const char *line, Parsed *out) {
    char work[1024];
    char *token = NULL;
    char *equal = NULL;
    size_t length = strlen(line);
    int index = 0;
    memset(out, 0, sizeof(*out));
    out->status = ST_OK;
    if (length >= sizeof(work)) {
        out->status = ST_SYNTAX;
        return out->status;
    }
    memcpy(work, line, length + 1);
    token = strtok(work, " \t\r\n\v\f");
    if (token == NULL) {
        return ST_OK;
    }
    if (!token_shape(token) || strlen(token) >= KS_MAX_VERB) {
        out->status = ST_SYNTAX;
        return out->status;
    }
    for (index = 0; token[index] != '\0'; index += 1) {
        out->verb[index] = (char)toupper((unsigned char)token[index]);
    }
    out->verb[index] = '\0';
    token = strtok(NULL, " \t\r\n\v\f");
    while (token != NULL) {
        if (out->count >= KS_MAX_FIELDS) {
            out->status = ST_BAD_ARG;
            return out->status;
        }
        equal = strchr(token, '=');
        if (equal == NULL || equal == token || equal[1] == '\0' || strchr(equal + 1, '=') != NULL) {
            out->status = ST_SYNTAX;
            return out->status;
        }
        equal[0] = '\0';
        if (!token_shape(token) || !token_shape(equal + 1) ||
            strlen(token) >= KS_MAX_KEY || strlen(equal + 1) >= KS_MAX_VALUE) {
            out->status = ST_SYNTAX;
            return out->status;
        }
        for (index = 0; token[index] != '\0'; index += 1) {
            out->keys[out->count][index] = (char)tolower((unsigned char)token[index]);
        }
        out->keys[out->count][index] = '\0';
        for (index = 0; out->keys[out->count][index] != '\0'; index += 1) {
            int prior = 0;
            for (prior = 0; prior < out->count; prior += 1) {
                if (strcmp(out->keys[prior], out->keys[out->count]) == 0) {
                    out->status = ST_BAD_ARG;
                    return out->status;
                }
            }
        }
        memcpy(out->values[out->count], equal + 1, strlen(equal + 1) + 1);
        out->count += 1;
        token = strtok(NULL, " \t\r\n\v\f");
    }
    return ST_OK;
}

StatusCode lex_int(const char *raw, int64_t low, int64_t high, int64_t *out) {
    size_t index = 0;
    size_t length = strlen(raw);
    int64_t value = 0;
    bool negative = false;
    if (length == 0) {
        return ST_SYNTAX;
    }
    if (raw[0] == '-') {
        negative = true;
        index = 1;
    }
    if (index == length) {
        return ST_SYNTAX;
    }
    for (; index < length; index += 1) {
        int digit = 0;
        if (!isdigit((unsigned char)raw[index])) {
            return ST_SYNTAX;
        }
        digit = raw[index] - '0';
        if (value > high / 10 || (value == high / 10 && digit > high % 10)) {
            return ST_DOMAIN;
        }
        value = value * 10 + digit;
    }
    if (negative) {
        value = -value;
    }
    if (value < low || value > high) {
        return ST_DOMAIN;
    }
    *out = value;
    return ST_OK;
}

StatusCode lex_id(const char *raw, char *out, size_t cap) {
    size_t length = strlen(raw);
    size_t index = 0;
    if (!token_shape(raw) || length > 12 || cap <= length) {
        return ST_SYNTAX;
    }
    for (index = 0; index < length; index += 1) {
        out[index] = (char)toupper((unsigned char)raw[index]);
    }
    out[length] = '\0';
    return ST_OK;
}

bool lex_has(const Parsed *parsed, const char *key) {
    int index = 0;
    for (index = 0; index < parsed->count; index += 1) {
        if (strcmp(parsed->keys[index], key) == 0) {
            return true;
        }
    }
    return false;
}

const char *lex_value(const Parsed *parsed, const char *key) {
    int index = 0;
    for (index = 0; index < parsed->count; index += 1) {
        if (strcmp(parsed->keys[index], key) == 0) {
            return parsed->values[index];
        }
    }
    return NULL;
}

StatusCode lex_exact(const Parsed *parsed, const char **names, int count) {
    int index = 0;
    int found = 0;
    if (parsed->count != count) {
        return ST_BAD_ARG;
    }
    for (index = 0; index < count; index += 1) {
        if (!lex_has(parsed, names[index])) {
            return ST_BAD_ARG;
        }
        found += 1;
    }
    return found == count ? ST_OK : ST_BAD_ARG;
}

StatusCode lex_optional(const Parsed *parsed, const char **names, int count) {
    int field = 0;
    for (field = 0; field < parsed->count; field += 1) {
        int allowed = 0;
        int index = 0;
        for (index = 0; index < count; index += 1) {
            if (strcmp(parsed->keys[field], names[index]) == 0) {
                allowed = 1;
                break;
            }
        }
        if (!allowed) {
            return ST_BAD_ARG;
        }
    }
    return ST_OK;
}
