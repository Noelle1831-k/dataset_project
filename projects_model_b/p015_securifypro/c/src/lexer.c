#include "common.h"

static bool lex_key_valid(const char *key)
{
    size_t index;
    if (key[0] == '\0' || !isalpha((unsigned char)key[0])) {
        return false;
    }
    for (index = 0; key[index] != '\0'; index += 1) {
        if (!isalpha((unsigned char)key[index]) && key[index] != '_') {
            return false;
        }
    }
    return true;
}

StatusCode lex_tokenize(const char *line, LineInput *out)
{
    char work[LINE_MAX_TEXT];
    char *token;
    size_t length = strlen(line);
    memset(out, 0, sizeof(*out));
    if (length >= sizeof(work)) {
        return ST_SYNTAX;
    }
    memcpy(work, line, length + 1);
    token = strtok(work, " \t\r\n");
    if (token == NULL) {
        return ST_OK;
    }
    if (strlen(token) >= COMMAND_MAX) {
        return ST_SYNTAX;
    }
    strcpy(out->command, token);
    token = strtok(NULL, " \t\r\n");
    while (token != NULL) {
        char *equals = strchr(token, '=');
        char *last = strrchr(token, '=');
        char *value;
        int index;
        if (equals == NULL || equals != last || equals == token || equals[1] == '\0') {
            return ST_SYNTAX;
        }
        if (out->npairs >= MAX_PAIRS) {
            return ST_SYNTAX;
        }
        *equals = '\0';
        value = equals + 1;
        if (strlen(token) >= KEY_MAX || strlen(value) >= VALUE_MAX || !lex_key_valid(token)) {
            return ST_SYNTAX;
        }
        for (index = 0; index < out->npairs; index += 1) {
            if (strcmp(out->pairs[index].key, token) == 0) {
                return ST_SYNTAX;
            }
        }
        strcpy(out->pairs[out->npairs].key, token);
        strcpy(out->pairs[out->npairs].value, value);
        out->npairs += 1;
        token = strtok(NULL, " \t\r\n");
    }
    return ST_OK;
}

StatusCode lex_parse_int(const char *raw, int64_t *out)
{
    size_t index = 0;
    int64_t value = 0;
    int sign = 1;
    if (raw[0] == '\0') {
        return ST_TYPE;
    }
    if (raw[0] == '-') {
        sign = -1;
        index = 1;
    }
    if (raw[index] == '\0') {
        return ST_TYPE;
    }
    for (; raw[index] != '\0'; index += 1) {
        int digit;
        if (!isdigit((unsigned char)raw[index])) {
            return ST_TYPE;
        }
        digit = raw[index] - '0';
        if (value > (LLONG_MAX - digit) / 10) {
            return ST_TYPE;
        }
        value = value * 10 + digit;
    }
    *out = value * sign;
    return ST_OK;
}

StatusCode lex_parse_id(const char *raw, char out[ID_MAX])
{
    size_t index;
    size_t length = strlen(raw);
    if (length < 1 || length > 24) {
        return ST_SYNTAX;
    }
    for (index = 0; index < length; index += 1) {
        unsigned char code = (unsigned char)raw[index];
        if (!isalnum(code) && raw[index] != '_' && raw[index] != '-') {
            return ST_SYNTAX;
        }
    }
    strcpy(out, raw);
    return ST_OK;
}

StatusCode lex_parse_bounded(const LineInput *line, const char *key,
                             int64_t low, int64_t high, bool has_default,
                             int64_t fallback, int64_t *out)
{
    const char *raw = lex_value(line, key);
    StatusCode code;
    int64_t value = 0;
    if (raw == NULL) {
        if (!has_default) {
            return ST_ARG;
        }
        *out = fallback;
        return ST_OK;
    }
    code = lex_parse_int(raw, &value);
    if (code != ST_OK) {
        return code;
    }
    if (value < low || value > high) {
        return ST_RANGE;
    }
    *out = value;
    return ST_OK;
}

StatusCode lex_reject_unknown(const LineInput *line, const char *const *allowed)
{
    int index;
    int aidx;
    for (index = 0; index < line->npairs; index += 1) {
        bool known = false;
        for (aidx = 0; allowed[aidx] != NULL; aidx += 1) {
            if (strcmp(line->pairs[index].key, allowed[aidx]) == 0) {
                known = true;
                break;
            }
        }
        if (!known) {
            return ST_FIELD;
        }
    }
    return ST_OK;
}

StatusCode lex_require_keys(const LineInput *line, const char *const *required)
{
    int index;
    for (index = 0; required[index] != NULL; index += 1) {
        if (!lex_has_key(line, required[index])) {
            return ST_ARG;
        }
    }
    return ST_OK;
}

bool lex_has_key(const LineInput *line, const char *key)
{
    int index;
    for (index = 0; index < line->npairs; index += 1) {
        if (strcmp(line->pairs[index].key, key) == 0) {
            return true;
        }
    }
    return false;
}

const char *lex_value(const LineInput *line, const char *key)
{
    int index;
    for (index = 0; index < line->npairs; index += 1) {
        if (strcmp(line->pairs[index].key, key) == 0) {
            return line->pairs[index].value;
        }
    }
    return NULL;
}

const char *lex_status_text(StatusCode code)
{
    switch (code) {
    case ST_OK: return "OK";
    case ST_CMD: return "CMD";
    case ST_SYNTAX: return "SYNTAX";
    case ST_FIELD: return "FIELD";
    case ST_ARG: return "ARG";
    case ST_TYPE: return "TYPE";
    case ST_RANGE: return "RANGE";
    case ST_VALUE: return "VALUE";
    case ST_DUP: return "DUP";
    case ST_NOTFOUND: return "NOTFOUND";
    case ST_EMPTY: return "EMPTY";
    case ST_INTERNAL: return "INTERNAL";
    default: return "INTERNAL";
    }
}
