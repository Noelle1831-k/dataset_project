#include "common.h"

static bool lex_key_char(char ch) {
    return (ch >= 'a' && ch <= 'z') || (ch >= '0' && ch <= '9') || ch == '_';
}

static bool lex_word_char(char ch) {
    return (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z') ||
           (ch >= '0' && ch <= '9') || ch == '_' || ch == '-';
}

const char *lex_arg(const ParsedLine *parsed, const char *key) {
    for (int i = 0; i < parsed->argc; ++i) {
        if (strcmp(parsed->args[i].key, key) == 0) {
            return parsed->args[i].value;
        }
    }
    return NULL;
}

bool lex_has_arg(const ParsedLine *parsed, const char *key) {
    return lex_arg(parsed, key) != NULL;
}

bool lex_tokenize(const char *line, ParsedLine *parsed, const char **error) {
    char copy[LINE_CAP];
    size_t length = strlen(line);
    parsed->command[0] = '\0';
    parsed->argc = 0;
    if (length >= sizeof(copy)) {
        *error = "SYNTAX";
        return false;
    }
    memcpy(copy, line, length + 1);
    char *token = strtok(copy, " \t\r\n\v\f");
    if (token == NULL) {
        return true;
    }
    if (strlen(token) >= sizeof(parsed->command)) {
        *error = "SYNTAX";
        return false;
    }
    snprintf(parsed->command, sizeof(parsed->command), "%s", token);
    for (size_t i = 0; parsed->command[i] != '\0'; ++i) {
        parsed->command[i] = (char)toupper((unsigned char)parsed->command[i]);
    }
    while ((token = strtok(NULL, " \t\r\n\v\f")) != NULL) {
        char *eq = strchr(token, '=');
        if (parsed->argc >= MAX_ARGS || eq == NULL || eq == token || eq[1] == '\0' ||
            strchr(eq + 1, '=') != NULL) {
            *error = "SYNTAX";
            return false;
        }
        size_t key_len = (size_t)(eq - token);
        size_t value_len = strlen(eq + 1);
        if (key_len >= sizeof(parsed->args[0].key) || value_len >= TOKEN_CAP) {
            *error = "SYNTAX";
            return false;
        }
        for (size_t i = 0; i < key_len; ++i) {
            if (!lex_key_char(token[i])) {
                *error = "SYNTAX";
                return false;
            }
        }
        memcpy(parsed->args[parsed->argc].key, token, key_len);
        parsed->args[parsed->argc].key[key_len] = '\0';
        memcpy(parsed->args[parsed->argc].value, eq + 1, value_len + 1);
        for (int i = 0; i < parsed->argc; ++i) {
            if (strcmp(parsed->args[i].key, parsed->args[parsed->argc].key) == 0) {
                *error = "SYNTAX";
                return false;
            }
        }
        parsed->argc += 1;
    }
    return true;
}

bool lex_decode_int(const char *token, int64_t *value) {
    if (token == NULL || token[0] == '\0') {
        return false;
    }
    size_t start = token[0] == '-' ? 1 : 0;
    if (token[start] == '\0') {
        return false;
    }
    for (size_t i = start; token[i] != '\0'; ++i) {
        if (token[i] < '0' || token[i] > '9') {
            return false;
        }
    }
    errno = 0;
    char *end = NULL;
    long long parsed = strtoll(token, &end, 10);
    if (errno == ERANGE || end == NULL || *end != '\0') {
        return false;
    }
    *value = (int64_t)parsed;
    return true;
}

bool lex_decode_word(const char *token, size_t limit, char *out) {
    if (token == NULL) {
        return false;
    }
    size_t length = strlen(token);
    if (length == 0 || length > limit || length > MAX_WORD) {
        return false;
    }
    for (size_t i = 0; i < length; ++i) {
        if (!lex_word_char(token[i])) {
            return false;
        }
    }
    memcpy(out, token, length + 1);
    return true;
}

bool lex_check_keys(const ParsedLine *parsed, const char *const *allowed, int nallowed,
                    const char *const *required, int nrequired, const char **error) {
    for (int i = 0; i < parsed->argc; ++i) {
        bool found = false;
        for (int j = 0; j < nallowed; ++j) {
            if (strcmp(parsed->args[i].key, allowed[j]) == 0) {
                found = true;
                break;
            }
        }
        if (!found) {
            *error = "SYNTAX";
            return false;
        }
    }
    for (int i = 0; i < nrequired; ++i) {
        if (!lex_has_arg(parsed, required[i])) {
            *error = "ARG";
            return false;
        }
    }
    return true;
}

bool lex_bounded(const ParsedLine *parsed, const char *key, int64_t low, int64_t high,
                 int64_t *value, const char **error) {
    const char *token = lex_arg(parsed, key);
    int64_t decoded = 0;
    if (token == NULL || !lex_decode_int(token, &decoded) ||
        decoded < low || decoded > high) {
        *error = "ARG";
        return false;
    }
    *value = decoded;
    return true;
}

bool lex_bounded_default(const ParsedLine *parsed, const char *key, int64_t low,
                         int64_t high, int64_t fallback, int64_t *value,
                         const char **error) {
    if (!lex_has_arg(parsed, key)) {
        *value = fallback;
        return true;
    }
    return lex_bounded(parsed, key, low, high, value, error);
}

bool lex_metric_name(const ParsedLine *parsed, char *metric) {
    const char *token = lex_arg(parsed, "metric");
    if (token == NULL) {
        return false;
    }
    size_t length = strlen(token);
    if (length == 0 || length > MAX_WORD) {
        return false;
    }
    for (size_t i = 0; i < length; ++i) {
        metric[i] = (char)tolower((unsigned char)token[i]);
    }
    metric[length] = '\0';
    return strcmp(metric, "speed") == 0 || strcmp(metric, "agility") == 0 ||
           strcmp(metric, "accuracy") == 0;
}
