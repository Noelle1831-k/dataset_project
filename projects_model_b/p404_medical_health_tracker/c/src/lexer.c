#include "common.h"

static bool key_allowed(const char *key, const char **allowed, int count) {
    for (int index = 0; index < count; ++index) {
        if (strcmp(key, allowed[index]) == 0) {
            return true;
        }
    }
    return false;
}

StatusCode lex_validate_keys(const LexLine *line, const char **required,
                             int nrequired, const char **optional,
                             int noptional) {
    for (int index = 0; index < line->npairs; ++index) {
        const char *key = line->pairs[index].key;
        if (!key_allowed(key, required, nrequired) &&
            !key_allowed(key, optional, noptional)) {
            return ST_BAD_ARG;
        }
    }
    for (int index = 0; index < nrequired; ++index) {
        if (lex_field(line, required[index]) == NULL) {
            return ST_BAD_ARG;
        }
    }
    return ST_OK;
}

const char *lex_field(const LexLine *line, const char *key) {
    for (int index = 0; index < line->npairs; ++index) {
        if (strcmp(line->pairs[index].key, key) == 0) {
            return line->pairs[index].value;
        }
    }
    return NULL;
}

bool lex_decode_int(const char *text, int64_t *out) {
    if (text == NULL || text[0] == '\0') {
        return false;
    }
    errno = 0;
    char *end = NULL;
    long long parsed = strtoll(text, &end, 10);
    if (end == text || *end != '\0') {
        return false;
    }
    if (errno == ERANGE) {
        *out = text[0] == '-' ? INT64_MIN : INT64_MAX;
    } else {
        *out = (int64_t)parsed;
    }
    return true;
}

bool lex_is_identifier(const char *text, size_t max_len) {
    if (text == NULL) {
        return false;
    }
    size_t length = strlen(text);
    if (length == 0 || length > max_len) {
        return false;
    }
    for (size_t index = 0; index < length; ++index) {
        unsigned char code = (unsigned char)text[index];
        if (!isalnum(code) && text[index] != '_' && text[index] != '-') {
            return false;
        }
    }
    return true;
}

StatusCode lex_parse_line(const char *line, LexLine *out) {
    char buffer[4096];
    if (line == NULL || strlen(line) >= sizeof(buffer)) {
        return ST_SYNTAX;
    }
    strcpy(buffer, line);
    char *token = strtok(buffer, " \t\r\n");
    if (token == NULL || strlen(token) >= P404_CMD_CAP) {
        return ST_SYNTAX;
    }
    for (size_t index = 0; token[index] != '\0'; ++index) {
        if (token[index] < 'A' || token[index] > 'Z') {
            return ST_SYNTAX;
        }
    }
    strcpy(out->command, token);
    out->npairs = 0;
    while ((token = strtok(NULL, " \t\r\n")) != NULL) {
        if (out->npairs >= P404_MAX_FIELDS) {
            return ST_SYNTAX;
        }
        char *equals = strchr(token, '=');
        if (equals == NULL || equals == token || equals[1] == '\0') {
            return ST_SYNTAX;
        }
        *equals = '\0';
        char *key = token;
        char *value = equals + 1;
        if (strlen(key) >= P404_KEY_CAP || strlen(value) >= P404_VALUE_CAP) {
            return ST_SYNTAX;
        }
        for (size_t index = 0; key[index] != '\0'; ++index) {
            if (key[index] < 'a' || key[index] > 'z') {
                return ST_SYNTAX;
            }
        }
        for (int prior = 0; prior < out->npairs; ++prior) {
            if (strcmp(out->pairs[prior].key, key) == 0) {
                return ST_SYNTAX;
            }
        }
        strcpy(out->pairs[out->npairs].key, key);
        strcpy(out->pairs[out->npairs].value, value);
        out->npairs += 1;
    }
    return ST_OK;
}
