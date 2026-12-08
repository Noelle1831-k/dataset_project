#include "common.h"

const char *st_code(StatusCode status) {
    switch (status) {
        case ST_BAD_ARG: return "E_ARG";
        case ST_SYNTAX: return "E_SYNTAX";
        case ST_RANGE: return "E_RANGE";
        case ST_NOT_FOUND: return "E_NOT_FOUND";
        case ST_DUPLICATE: return "E_DUPLICATE";
        case ST_ROLLBACK: return "E_ROLLBACK";
        case ST_EMPTY: return "E_EMPTY";
        case ST_CMD: return "E_CMD";
        case ST_STATE: return "E_STATE";
        case ST_OK: break;
    }
    return "E_STATE";
}

static bool ascii_alpha(char ch) {
    return (ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z');
}

static bool ascii_digit(char ch) {
    return ch >= '0' && ch <= '9';
}

static bool key_text(const char *text) {
    if (*text == '\0') {
        return false;
    }
    for (const char *p = text; *p != '\0'; ++p) {
        if (!(ascii_alpha(*p) || ascii_digit(*p) || *p == '_')) {
            return false;
        }
    }
    return true;
}

const char *lex_value(const ParsedLine *parsed, const char *key) {
    for (int i = 0; i < parsed->count; ++i) {
        if (strcmp(parsed->pairs[i].key, key) == 0) {
            return parsed->pairs[i].value;
        }
    }
    return NULL;
}

StatusCode lex_parse_line(const char *line, ParsedLine *parsed) {
    memset(parsed, 0, sizeof(*parsed));
    if (line == NULL) {
        return ST_SYNTAX;
    }
    size_t length = strlen(line);
    if (length == 0 || length >= MAX_LINE_LEN) {
        return ST_SYNTAX;
    }
    char copy[MAX_LINE_LEN];
    memcpy(copy, line, length + 1);
    char *token = strtok(copy, " \t");
    if (token == NULL) {
        return ST_SYNTAX;
    }
    if (strlen(token) >= sizeof(parsed->verb)) {
        return ST_SYNTAX;
    }
    snprintf(parsed->verb, sizeof(parsed->verb), "%s", token);
    for (char *p = parsed->verb; *p != '\0'; ++p) {
        if (!ascii_alpha(*p)) {
            return ST_SYNTAX;
        }
        *p = (char)toupper((unsigned char)*p);
    }
    while ((token = strtok(NULL, " \t")) != NULL) {
        char *eq = strchr(token, '=');
        if (eq == NULL || strchr(eq + 1, '=') != NULL) {
            return ST_SYNTAX;
        }
        *eq = '\0';
        char key[MAX_KEY_LEN];
        char value[MAX_VALUE_LEN];
        if (strlen(token) >= sizeof(key) || strlen(eq + 1) >= sizeof(value)) {
            return ST_BAD_ARG;
        }
        snprintf(key, sizeof(key), "%s", token);
        snprintf(value, sizeof(value), "%s", eq + 1);
        for (char *p = key; *p != '\0'; ++p) {
            *p = (char)tolower((unsigned char)*p);
        }
        if (!key_text(key) || value[0] == '\0') {
            return ST_SYNTAX;
        }
        if (lex_value(parsed, key) != NULL) {
            return ST_BAD_ARG;
        }
        if (parsed->count >= MAX_KEYS) {
            return ST_BAD_ARG;
        }
        snprintf(parsed->pairs[parsed->count].key, MAX_KEY_LEN, "%s", key);
        snprintf(parsed->pairs[parsed->count].value, MAX_VALUE_LEN, "%s", value);
        parsed->count += 1;
    }
    return ST_OK;
}

StatusCode lex_parse_int(const ParsedLine *parsed, const char *key,
                         int low, int high, bool required, int64_t fallback,
                         int64_t *out) {
    const char *raw = lex_value(parsed, key);
    if (raw == NULL) {
        if (required) {
            return ST_BAD_ARG;
        }
        *out = fallback;
        return ST_OK;
    }
    for (const char *p = raw; *p != '\0'; ++p) {
        if (!ascii_digit(*p)) {
            return ST_BAD_ARG;
        }
    }
    if (raw[0] == '0' && raw[1] != '\0') {
        return ST_BAD_ARG;
    }
    errno = 0;
    long long number = strtoll(raw, NULL, 10);
    if (errno == ERANGE || number < low || number > high) {
        return ST_RANGE;
    }
    *out = (int64_t)number;
    return ST_OK;
}

StatusCode lex_parse_bool(const ParsedLine *parsed, const char *key,
                          bool required, int fallback, int *out) {
    const char *raw = lex_value(parsed, key);
    if (raw == NULL) {
        if (required) {
            return ST_BAD_ARG;
        }
        *out = fallback;
        return ST_OK;
    }
    if (strcmp(raw, "0") == 0) {
        *out = 0;
        return ST_OK;
    }
    if (strcmp(raw, "1") == 0) {
        *out = 1;
        return ST_OK;
    }
    return ST_BAD_ARG;
}

StatusCode lex_parse_id(const ParsedLine *parsed, const char *key,
                        bool required, char out[MAX_ID_LEN + 1]) {
    const char *raw = lex_value(parsed, key);
    if (raw == NULL) {
        if (required) {
            return ST_BAD_ARG;
        }
        out[0] = '\0';
        return ST_OK;
    }
    size_t length = strlen(raw);
    if (length == 0 || length > MAX_ID_LEN) {
        return ST_RANGE;
    }
    for (const char *p = raw; *p != '\0'; ++p) {
        if (!(ascii_alpha(*p) || ascii_digit(*p) || *p == '_' || *p == '-')) {
            return ST_BAD_ARG;
        }
    }
    snprintf(out, MAX_ID_LEN + 1, "%s", raw);
    return ST_OK;
}

StatusCode lex_reject_unknown(const ParsedLine *parsed,
                              const char *const allowed[], int allowed_count) {
    for (int i = 0; i < parsed->count; ++i) {
        bool found = false;
        for (int j = 0; j < allowed_count; ++j) {
            if (strcmp(parsed->pairs[i].key, allowed[j]) == 0) {
                found = true;
                break;
            }
        }
        if (!found) {
            return ST_BAD_ARG;
        }
    }
    return ST_OK;
}
