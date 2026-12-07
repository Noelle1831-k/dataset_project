#include "common.h"

static const char *skip_space(const char *p)
{
    while (*p != '\0' && isspace((unsigned char)*p) != 0) {
        p += 1;
    }
    return p;
}

const char *lex_arg(const LexResult *result, const char *key)
{
    int i;
    for (i = 0; i < result->nargs; i += 1) {
        if (strcmp(result->args[i].key, key) == 0) {
            return result->args[i].value;
        }
    }
    return NULL;
}

LexStatus lex_split(const char *line, LexResult *out)
{
    const char *p = skip_space(line);
    const char *start;
    size_t length;
    int i;
    memset(out, 0, sizeof(*out));
    if (*p == '\0') {
        return LEX_EMPTY;
    }
    start = p;
    while (*p != '\0' && isspace((unsigned char)*p) == 0) {
        p += 1;
    }
    length = (size_t)(p - start);
    if (length == 0 || length >= sizeof(out->cmd)) {
        return LEX_SYNTAX;
    }
    for (i = 0; i < (int)length; i += 1) {
        out->cmd[i] = (char)toupper((unsigned char)start[i]);
    }
    out->cmd[length] = '\0';
    while (true) {
        const char *equal;
        const char *second;
        const char *key_start;
        const char *value_start;
        size_t key_len;
        size_t value_len;
        p = skip_space(p);
        if (*p == '\0') {
            return LEX_OK;
        }
        start = p;
        while (*p != '\0' && isspace((unsigned char)*p) == 0) {
            p += 1;
        }
        equal = strchr(start, '=');
        second = (equal == NULL) ? NULL : strchr(equal + 1, '=');
        if (equal == NULL || equal >= p ||
            (second != NULL && second < p)) {
            return LEX_SYNTAX;
        }
        key_start = start;
        value_start = equal + 1;
        key_len = (size_t)(equal - key_start);
        value_len = (size_t)(p - value_start);
        if (key_len == 0 || value_len == 0 || out->nargs >= MAX_ARGS ||
            key_len >= sizeof(out->args[0].key) || value_len >= sizeof(out->args[0].value)) {
            return LEX_SYNTAX;
        }
        for (i = 0; i < (int)key_len; i += 1) {
            out->args[out->nargs].key[i] =
                (char)tolower((unsigned char)key_start[i]);
        }
        out->args[out->nargs].key[key_len] = '\0';
        memcpy(out->args[out->nargs].value, value_start, value_len);
        out->args[out->nargs].value[value_len] = '\0';
        for (i = 0; i < out->nargs; i += 1) {
            if (strcmp(out->args[i].key, out->args[out->nargs].key) == 0) {
                return LEX_SYNTAX;
            }
        }
        out->nargs += 1;
        p = skip_space(p);
        if (*p == '\0') {
            return LEX_OK;
        }
    }
}

bool lex_int(const char *raw, int64_t low, int64_t high, int64_t *value)
{
    size_t i = 0;
    bool negative = false;
    bool overflow = false;
    int64_t result = 0;
    if (raw == NULL || raw[0] == '\0') {
        return false;
    }
    if (raw[0] == '+' || raw[0] == '-') {
        negative = raw[0] == '-';
        i = 1;
    }
    if (raw[i] == '\0') {
        return false;
    }
    for (; raw[i] != '\0'; i += 1) {
        int digit;
        if (isdigit((unsigned char)raw[i]) == 0) {
            return false;
        }
        digit = raw[i] - '0';
        if (result > 1000000000000LL / 10) {
            overflow = true;
        } else {
            result = result * 10 + digit;
        }
    }
    if (overflow) {
        return false;
    }
    if (negative) {
        result = -result;
    }
    if (result < low || result > high) {
        return false;
    }
    *value = result;
    return true;
}

bool lex_token(const char *raw, size_t max_len, char *out, size_t out_cap)
{
    size_t i;
    if (raw == NULL || raw[0] == '\0' || strlen(raw) > max_len) {
        return false;
    }
    for (i = 0; raw[i] != '\0'; i += 1) {
        if (isalnum((unsigned char)raw[i]) == 0 && raw[i] != '_' && raw[i] != '-') {
            return false;
        }
        if (i + 1 >= out_cap) {
            return false;
        }
        out[i] = (char)toupper((unsigned char)raw[i]);
    }
    out[i] = '\0';
    return true;
}

bool lex_role(const char *raw, char *out, size_t out_cap)
{
    size_t i;
    if (raw == NULL || raw[0] == '\0' || strlen(raw) >= out_cap) {
        return false;
    }
    for (i = 0; raw[i] != '\0'; i += 1) {
        out[i] = (char)tolower((unsigned char)raw[i]);
    }
    out[i] = '\0';
    return strcmp(out, "tank") == 0 || strcmp(out, "healer") == 0 ||
           strcmp(out, "dps") == 0 || strcmp(out, "support") == 0;
}

bool lex_enum(const char *raw, const char *const *allowed, int count,
              char *out, size_t out_cap)
{
    int i;
    char lowered[TOKEN_CAP];
    if (raw == NULL || strlen(raw) >= sizeof(lowered) || strlen(raw) >= out_cap) {
        return false;
    }
    for (i = 0; raw[i] != '\0'; i += 1) {
        lowered[i] = (char)tolower((unsigned char)raw[i]);
    }
    lowered[i] = '\0';
    for (i = 0; i < count; i += 1) {
        if (strcmp(lowered, allowed[i]) == 0) {
            strcpy(out, lowered);
            return true;
        }
    }
    return false;
}

bool lex_exact(const LexResult *result, const char *const *required, int count)
{
    int i;
    if (result->nargs != count) {
        return false;
    }
    for (i = 0; i < count; i += 1) {
        if (lex_arg(result, required[i]) == NULL) {
            return false;
        }
    }
    return true;
}

bool lex_optional(const LexResult *result, const char *const *required, int required_count,
                  const char *const *optional, int optional_count)
{
    int i;
    int j;
    for (i = 0; i < required_count; i += 1) {
        if (lex_arg(result, required[i]) == NULL) {
            return false;
        }
    }
    for (i = 0; i < result->nargs; i += 1) {
        bool allowed = false;
        for (j = 0; j < required_count; j += 1) {
            if (strcmp(result->args[i].key, required[j]) == 0) {
                allowed = true;
            }
        }
        for (j = 0; j < optional_count; j += 1) {
            if (strcmp(result->args[i].key, optional[j]) == 0) {
                allowed = true;
            }
        }
        if (!allowed) {
            return false;
        }
    }
    return true;
}
