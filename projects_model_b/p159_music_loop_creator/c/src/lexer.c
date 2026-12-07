#include "common.h"

static bool key_is_lower(const char *key)
{
    for (const char *p = key; *p != '\0' && *p != '='; ++p) {
        if (*p >= 'A' && *p <= 'Z') {
            return false;
        }
    }
    return true;
}

StatusCode lex_parse(const char *line, Parsed *out)
{
    const char *p = line;
    out->count = 0;
    while (isspace((unsigned char)*p)) {
        ++p;
    }
    size_t command_len = 0;
    while (*p != '\0' && !isspace((unsigned char)*p)) {
        if (command_len + 1 >= sizeof(out->command)) {
            return ST_SYNTAX;
        }
        out->command[command_len] = (char)toupper((unsigned char)*p);
        ++command_len;
        ++p;
    }
    out->command[command_len] = '\0';
    if (command_len == 0) {
        return ST_SYNTAX;
    }
    while (true) {
        while (isspace((unsigned char)*p)) {
            ++p;
        }
        if (*p == '\0') {
            break;
        }
        char token[128];
        size_t token_len = 0;
        while (*p != '\0' && !isspace((unsigned char)*p)) {
            if (token_len + 1 >= sizeof(token)) {
                return ST_SYNTAX;
            }
            token[token_len] = *p;
            ++token_len;
            ++p;
        }
        token[token_len] = '\0';
        const char *equals = strchr(token, '=');
        if (equals == NULL || equals == token || equals[1] == '\0' ||
            strchr(equals + 1, '=') != NULL) {
            return ST_SYNTAX;
        }
        const size_t key_len = (size_t)(equals - token);
        const size_t value_len = strlen(equals + 1);
        if (key_len >= MAX_KEY || value_len >= MAX_VALUE || out->count >= MAX_TOKENS) {
            return ST_SYNTAX;
        }
        if (!key_is_lower(token)) {
            return ST_SYNTAX;
        }
        for (int index = 0; index < out->count; ++index) {
            if (strlen(out->keys[index]) == key_len &&
                strncmp(out->keys[index], token, key_len) == 0) {
                return ST_SYNTAX;
            }
        }
        memcpy(out->keys[out->count], token, key_len);
        out->keys[out->count][key_len] = '\0';
        memcpy(out->vals[out->count], equals + 1, value_len + 1);
        out->count += 1;
    }
    return ST_OK;
}

const char *lex_get(const Parsed *parsed, const char *key)
{
    for (int index = 0; index < parsed->count; ++index) {
        if (strcmp(parsed->keys[index], key) == 0) {
            return parsed->vals[index];
        }
    }
    return NULL;
}

StatusCode lex_check(const Parsed *parsed, const char *const required[], int nreq,
                     const char *const optional[], int nopt)
{
    for (int index = 0; index < parsed->count; ++index) {
        bool known = false;
        for (int item = 0; item < nreq; ++item) {
            if (strcmp(parsed->keys[index], required[item]) == 0) {
                known = true;
            }
        }
        for (int item = 0; item < nopt; ++item) {
            if (strcmp(parsed->keys[index], optional[item]) == 0) {
                known = true;
            }
        }
        if (!known) {
            return ST_BAD_ARG;
        }
    }
    for (int item = 0; item < nreq; ++item) {
        if (lex_get(parsed, required[item]) == NULL) {
            return ST_BAD_ARG;
        }
    }
    return ST_OK;
}

StatusCode lex_int(const char *raw, int64_t low, int64_t high, int64_t *out)
{
    const char *p = raw;
    bool negative = false;
    if (*p == '-') {
        negative = true;
        ++p;
    }
    if (*p == '\0') {
        return ST_TYPE;
    }
    uint64_t accumulator = 0;
    for (; *p != '\0'; ++p) {
        if (!isdigit((unsigned char)*p)) {
            return ST_TYPE;
        }
        const uint64_t digit = (uint64_t)(*p - '0');
        if (accumulator > ((uint64_t)INT64_MAX - digit) / 10) {
            return ST_RANGE;
        }
        accumulator = accumulator * 10 + digit;
    }
    const int64_t value = negative ? -(int64_t)accumulator : (int64_t)accumulator;
    if (value < low || value > high) {
        return ST_RANGE;
    }
    *out = value;
    return ST_OK;
}

const char *status_name(StatusCode code)
{
    switch (code) {
    case ST_OK: return "OK";
    case ST_BAD_ARG: return "ARG";
    case ST_NOT_FOUND: return "NOT_FOUND";
    case ST_RANGE: return "RANGE";
    case ST_TYPE: return "TYPE";
    case ST_SYNTAX: return "SYNTAX";
    case ST_DUPLICATE: return "DUPLICATE";
    case ST_HISTORY: return "HISTORY";
    case ST_UNKNOWN: return "UNKNOWN_CMD";
    default: return "INTERNAL";
    }
}
