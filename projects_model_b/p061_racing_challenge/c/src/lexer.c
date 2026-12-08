#include "common.h"

const char *lex_status_text(StatusCode code) {
    switch (code) {
        case ST_OK: return "OK";
        case ST_BAD_ARG: return "ARG";
        case ST_NOT_FOUND: return "NOT_FOUND";
        case ST_EMPTY: return "EMPTY";
        case ST_DUPLICATE: return "DUPLICATE";
        case ST_RANGE: return "RANGE";
        case ST_UNKNOWN: return "UNKNOWN";
        case ST_SYNTAX: return "SYNTAX";
    }
    return "ARG";
}

static bool valid_command(const char *word) {
    if (word == NULL || word[0] == '\0' || !isalpha((unsigned char)word[0])) {
        return false;
    }
    for (size_t i = 1; word[i] != '\0'; ++i) {
        if (!isalnum((unsigned char)word[i]) && word[i] != '_') {
            return false;
        }
    }
    return true;
}

static bool valid_key(const char *word) {
    if (word == NULL || word[0] == '\0' || !islower((unsigned char)word[0])) {
        return false;
    }
    for (size_t i = 1; word[i] != '\0'; ++i) {
        if (!islower((unsigned char)word[i]) &&
            !isdigit((unsigned char)word[i]) && word[i] != '_') {
            return false;
        }
    }
    return true;
}

static bool valid_value(const char *word) {
    if (word == NULL || word[0] == '\0') {
        return false;
    }
    for (size_t i = 0; word[i] != '\0'; ++i) {
        unsigned char ch = (unsigned char)word[i];
        if (!isalnum(ch) && ch != '_' && ch != '.' && ch != ':' &&
            ch != '+' && ch != '-') {
            return false;
        }
    }
    return true;
}

const char *lex_value(const Params *params, const char *key) {
    for (int i = 0; i < params->count; ++i) {
        if (strcmp(params->keys[i], key) == 0) {
            return params->values[i];
        }
    }
    return NULL;
}

StatusCode lex_tokenize(const char *line, char *command, Params *params) {
    char work[LINE_CAP];
    size_t length = strlen(line);
    if (length >= sizeof(work)) {
        return ST_SYNTAX;
    }
    memcpy(work, line, length + 1);
    params->count = 0;
    char *word = strtok(work, " \t\r\n");
    if (word == NULL || !valid_command(word)) {
        return ST_SYNTAX;
    }
    size_t index = 0;
    for (; word[index] != '\0' && index < VALUE_CAP - 1; ++index) {
        command[index] = (char)toupper((unsigned char)word[index]);
    }
    command[index] = '\0';
    word = strtok(NULL, " \t\r\n");
    while (word != NULL) {
        char *equals = strchr(word, '=');
        if (equals == NULL || equals == word || equals[1] == '\0' ||
            strchr(equals + 1, '=') != NULL || params->count >= MAX_PARAMS) {
            return ST_SYNTAX;
        }
        *equals = '\0';
        char *key = word;
        char *raw = equals + 1;
        if (!valid_key(key) || !valid_value(raw)) {
            return ST_SYNTAX;
        }
        if (lex_value(params, key) != NULL) {
            return ST_SYNTAX;
        }
        strncpy(params->keys[params->count], key, KEY_CAP - 1);
        strncpy(params->values[params->count], raw, VALUE_CAP - 1);
        params->keys[params->count][KEY_CAP - 1] = '\0';
        params->values[params->count][VALUE_CAP - 1] = '\0';
        params->count += 1;
        word = strtok(NULL, " \t\r\n");
    }
    return ST_OK;
}

StatusCode lex_parse_int(const char *raw, int64_t low, int64_t high, int64_t *out) {
    if (raw == NULL || raw[0] == '\0') {
        return ST_BAD_ARG;
    }
    size_t index = 0;
    bool negative = false;
    if (raw[0] == '+' || raw[0] == '-') {
        negative = raw[0] == '-';
        index = 1;
    }
    if (raw[index] == '\0') {
        return ST_BAD_ARG;
    }
    int64_t value = 0;
    for (; raw[index] != '\0'; ++index) {
        if (!isdigit((unsigned char)raw[index])) {
            return ST_BAD_ARG;
        }
        int digit = raw[index] - '0';
        if (value > (INT64_MAX - digit) / 10) {
            return ST_RANGE;
        }
        value = value * 10 + digit;
    }
    if (negative) {
        value = -value;
    }
    if (value < low || value > high) {
        return ST_RANGE;
    }
    *out = value;
    return ST_OK;
}

StatusCode lex_parse_id(const char *raw, const char **out) {
    if (raw == NULL || raw[0] == '\0' || strlen(raw) > 16) {
        return ST_BAD_ARG;
    }
    for (size_t i = 0; raw[i] != '\0'; ++i) {
        unsigned char ch = (unsigned char)raw[i];
        if (!isalnum(ch) && ch != '_' && ch != '-') {
            return ST_BAD_ARG;
        }
    }
    *out = raw;
    return ST_OK;
}

StatusCode lex_parse_choice(const char *raw, const char *const *choices, int count,
                            const char **out) {
    char lower[VALUE_CAP];
    if (raw == NULL || strlen(raw) >= sizeof(lower)) {
        return ST_BAD_ARG;
    }
    size_t i;
    for (i = 0; raw[i] != '\0'; ++i) {
        lower[i] = (char)tolower((unsigned char)raw[i]);
    }
    lower[i] = '\0';
    for (int index = 0; index < count; ++index) {
        if (strcmp(lower, choices[index]) == 0) {
            *out = choices[index];
            return ST_OK;
        }
    }
    return ST_BAD_ARG;
}

StatusCode lex_require(const Params *params, const char *const *keys, int count) {
    for (int i = 0; i < count; ++i) {
        if (lex_value(params, keys[i]) == NULL) {
            return ST_BAD_ARG;
        }
    }
    return ST_OK;
}

StatusCode lex_reject_extra(const Params *params, const char *const *allowed, int count) {
    for (int i = 0; i < params->count; ++i) {
        bool found = false;
        for (int j = 0; j < count; ++j) {
            if (strcmp(params->keys[i], allowed[j]) == 0) {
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
