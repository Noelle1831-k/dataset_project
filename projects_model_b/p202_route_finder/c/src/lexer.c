#include "common.h"

const char *lex_status_code(StatusCode status) {
    switch (status) {
        case ST_BAD_ARG: return "BAD_ARG";
        case ST_BAD_ID: return "BAD_ID";
        case ST_BAD_FIELD: return "BAD_FIELD";
        case ST_BAD_MODE: return "BAD_MODE";
        case ST_DUP_ID: return "DUP_ID";
        case ST_NOT_FOUND: return "NOT_FOUND";
        case ST_NO_ROUTE: return "NO_ROUTE";
        case ST_ROLLBACK_RANGE: return "ROLLBACK_RANGE";
        case ST_EMPTY_JOURNAL: return "EMPTY_JOURNAL";
        case ST_UNKNOWN_CMD: return "UNKNOWN_CMD";
        default: return "OK";
    }
}

bool lex_valid_name(const char *text) {
    size_t i;
    size_t length;
    if (text == NULL) {
        return false;
    }
    length = strlen(text);
    if (length == 0 || length > MAX_NAME_LEN) {
        return false;
    }
    if (!((text[0] >= 'A' && text[0] <= 'Z')
          || (text[0] >= 'a' && text[0] <= 'z'))) {
        return false;
    }
    for (i = 1; i < length; ++i) {
        char ch = text[i];
        bool letter = (ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z');
        bool digit = ch >= '0' && ch <= '9';
        if (!(letter || digit || ch == '_')) {
            return false;
        }
    }
    return true;
}

bool lex_parse_int(const char *text, int64_t low, int64_t high, int64_t *out) {
    size_t i = 0;
    int64_t value = 0;
    if (text == NULL || text[0] == '\0') {
        return false;
    }
    if (text[0] == '+') {
        i = 1;
    }
    if (text[i] == '\0') {
        return false;
    }
    for (; text[i] != '\0'; ++i) {
        char ch = text[i];
        if (ch < '0' || ch > '9') {
            return false;
        }
        value = value * 10 + (ch - '0');
        if (value > high) {
            return false;
        }
    }
    if (value < low) {
        return false;
    }
    *out = value;
    return true;
}

int lex_tokenize(char *line, char **tokens, int max_tokens) {
    char *token;
    int count = 0;
    const char *delimiters = " \t\r\n\v\f";
    token = strtok(line, delimiters);
    while (token != NULL && count < max_tokens) {
        tokens[count++] = token;
        token = strtok(NULL, delimiters);
    }
    return count;
}

bool lex_pair(char *token, char **key, char **value) {
    char *eq;
    if (token == NULL) {
        return false;
    }
    eq = strchr(token, '=');
    if (eq == NULL || eq == token) {
        return false;
    }
    *eq = '\0';
    *key = token;
    *value = eq + 1;
    if ((*value)[0] == '\0' || strchr(*value, '=') != NULL) {
        return false;
    }
    return true;
}

StatusCode lex_decode_fields(char **tokens, int count,
                             const char *allowed[], int allowed_count,
                             char **keys, char **vals, int *field_count) {
    int i;
    int j;
    int n = 0;
    for (i = 0; i < count; ++i) {
        char *key;
        char *value;
        bool known = false;
        if (!lex_pair(tokens[i], &key, &value)) {
            return ST_BAD_ARG;
        }
        for (j = 0; j < allowed_count; ++j) {
            if (strcmp(key, allowed[j]) == 0) {
                known = true;
                break;
            }
        }
        if (!known) {
            return ST_BAD_FIELD;
        }
        for (j = 0; j < n; ++j) {
            if (strcmp(key, keys[j]) == 0) {
                return ST_BAD_ARG;
            }
        }
        keys[n] = key;
        vals[n] = value;
        ++n;
    }
    *field_count = n;
    return ST_OK;
}
