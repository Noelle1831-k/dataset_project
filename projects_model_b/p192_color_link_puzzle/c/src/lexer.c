#include "common.h"

const char *st_name(StatusCode status) {
    switch (status) {
        case ST_OK: return "OK";
        case ST_SYNTAX: return "SYNTAX";
        case ST_BAD_ARG: return "ARG";
        case ST_BOUNDS: return "BOUNDS";
        case ST_STATE: return "STATE";
        case ST_COLOR: return "COLOR";
        case ST_ADJ: return "ADJ";
        case ST_LIMIT: return "LIMIT";
        case ST_EMPTY: return "EMPTY";
        case ST_NOT_FOUND: return "NOT_FOUND";
        default: return "INTERNAL";
    }
}

static bool decode_i64(const char *raw, int64_t *out) {
    if (raw == NULL || raw[0] == '\0') return false;
    int index = raw[0] == '-' ? 1 : 0;
    if (raw[index] == '\0') return false;
    bool negative = raw[0] == '-';
    uint64_t limit = negative ? UINT64_C(9223372036854775808) : UINT64_C(9223372036854775807);
    uint64_t value = 0;
    for (; raw[index] != '\0'; ++index) {
        if (!isdigit((unsigned char)raw[index])) return false;
        uint64_t digit = (uint64_t)(raw[index] - '0');
        if (value > (limit - digit) / 10) return false;
        value = value * 10 + digit;
    }
    if (negative) {
        *out = value == UINT64_C(9223372036854775808) ? INT64_MIN : -(int64_t)value;
    } else {
        *out = (int64_t)value;
    }
    return true;
}

StatusCode lex_parse(const char *line, Parsed *parsed) {
    char work[MAX_LINE];
    if (snprintf(work, sizeof(work), "%s", line) >= (int)sizeof(work)) return ST_BAD_ARG;
    parsed->pair_count = 0;
    char *token = strtok(work, " \t\r\n");
    if (token == NULL) return ST_SYNTAX;
    size_t length = strlen(token);
    if (length >= sizeof(parsed->command)) return ST_BAD_ARG;
    for (size_t i = 0; i <= length; ++i) {
        parsed->command[i] = (char)toupper((unsigned char)token[i]);
    }
    while ((token = strtok(NULL, " \t\r\n")) != NULL) {
        if (parsed->pair_count >= MAX_PAIRS) return ST_BAD_ARG;
        char *equals = strchr(token, '=');
        if (equals == NULL) return ST_SYNTAX;
        *equals = '\0';
        const char *key = token;
        const char *raw = equals + 1;
        if (key[0] == '\0' || raw[0] == '\0') return ST_BAD_ARG;
        if (strlen(key) >= KEY_SIZE || strlen(raw) >= VALUE_SIZE) return ST_BAD_ARG;
        char lower_key[KEY_SIZE];
        size_t key_len = strlen(key);
        for (size_t i = 0; i < key_len; ++i) {
            lower_key[i] = (char)tolower((unsigned char)key[i]);
        }
        lower_key[key_len] = '\0';
        for (int i = 0; i < parsed->pair_count; ++i) {
            if (strcmp(parsed->pairs[i].key, lower_key) == 0) return ST_BAD_ARG;
        }
        snprintf(parsed->pairs[parsed->pair_count].key, KEY_SIZE, "%s", lower_key);
        snprintf(parsed->pairs[parsed->pair_count].value, VALUE_SIZE, "%s", raw);
        parsed->pair_count += 1;
    }
    return ST_OK;
}

bool lex_has(const Parsed *parsed, const char *key) {
    for (int i = 0; i < parsed->pair_count; ++i) {
        if (strcmp(parsed->pairs[i].key, key) == 0) return true;
    }
    return false;
}

const char *lex_raw(const Parsed *parsed, const char *key) {
    for (int i = 0; i < parsed->pair_count; ++i) {
        if (strcmp(parsed->pairs[i].key, key) == 0) return parsed->pairs[i].value;
    }
    return NULL;
}

StatusCode lex_ensure(const Parsed *parsed, const char *const allowed[], int count) {
    for (int i = 0; i < parsed->pair_count; ++i) {
        bool known = false;
        for (int j = 0; j < count; ++j) {
            if (strcmp(parsed->pairs[i].key, allowed[j]) == 0) known = true;
        }
        if (!known) return ST_BAD_ARG;
    }
    return ST_OK;
}

StatusCode lex_get_int(const Parsed *parsed, const char *key, int64_t fallback, int64_t *out) {
    const char *raw = lex_raw(parsed, key);
    if (raw == NULL) {
        *out = fallback;
        return ST_OK;
    }
    return decode_i64(raw, out) ? ST_OK : ST_BAD_ARG;
}

StatusCode lex_required_int(const Parsed *parsed, const char *key, int64_t *out) {
    const char *raw = lex_raw(parsed, key);
    if (raw == NULL) return ST_BAD_ARG;
    return decode_i64(raw, out) ? ST_OK : ST_BAD_ARG;
}

StatusCode lex_range(int64_t value, int64_t low, int64_t high, int64_t *out) {
    if (value < low || value > high) return ST_BOUNDS;
    *out = value;
    return ST_OK;
}

StatusCode lex_no_args(const Parsed *parsed) {
    return parsed->pair_count == 0 ? ST_OK : ST_BAD_ARG;
}
