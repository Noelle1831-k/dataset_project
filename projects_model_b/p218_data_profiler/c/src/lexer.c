#include "common.h"

static void copy_upper(char *out, const char *text) {
    size_t index = 0;
    while (text[index] != '\0') {
        out[index] = (char)toupper((unsigned char)text[index]);
        index += 1;
    }
    out[index] = '\0';
}

StatusCode lex_tokenize(const char *line, LexLine *out) {
    char copy[P218_MAX_LINE];
    size_t length = strlen(line);
    if (length >= sizeof(copy)) {
        return ST_BAD_ARG;
    }
    memcpy(copy, line, length + 1);
    memset(out, 0, sizeof(*out));
    char *cursor = copy;
    while (*cursor != '\0' && isspace((unsigned char)*cursor)) {
        cursor += 1;
    }
    if (*cursor == '\0') {
        return ST_EMPTY;
    }
    char *token = strtok(cursor, " \t\r\n");
    copy_upper(out->command, token);
    if (out->command[0] == '\0') {
        return ST_BAD_ARG;
    }
    while ((token = strtok(NULL, " \t\r\n")) != NULL) {
        if (out->count >= P218_MAX_PARAMS) {
            return ST_BAD_ARG;
        }
        char *equals = strchr(token, '=');
        if (equals == NULL || strchr(equals + 1, '=') != NULL) {
            return ST_BAD_ARG;
        }
        size_t key_length = (size_t)(equals - token);
        size_t value_length = strlen(equals + 1);
        if (key_length == 0 || key_length >= P218_MAX_KEY
            || value_length == 0 || value_length >= P218_MAX_VALUE) {
            return ST_BAD_ARG;
        }
        for (size_t index = 0; index < key_length; ++index) {
            out->params[out->count].key[index] =
                (char)tolower((unsigned char)token[index]);
        }
        out->params[out->count].key[key_length] = '\0';
        memcpy(out->params[out->count].value, equals + 1, value_length + 1);
        for (int prior = 0; prior < out->count; ++prior) {
            if (strcmp(out->params[prior].key, out->params[out->count].key) == 0) {
                return ST_BAD_ARG;
            }
        }
        out->count += 1;
    }
    return ST_OK;
}

const char *lex_get(const LexLine *line, const char *key) {
    for (int index = 0; index < line->count; ++index) {
        if (strcmp(line->params[index].key, key) == 0) {
            return line->params[index].value;
        }
    }
    return NULL;
}

bool lex_has(const LexLine *line, const char *key) {
    return lex_get(line, key) != NULL;
}

StatusCode lex_check_allowed(const LexLine *line, const char *const *allowed, size_t allowed_count) {
    for (int index = 0; index < line->count; ++index) {
        bool known = false;
        for (size_t slot = 0; slot < allowed_count; ++slot) {
            if (strcmp(line->params[index].key, allowed[slot]) == 0) {
                known = true;
                break;
            }
        }
        if (!known) {
            return ST_BAD_ARG;
        }
    }
    return ST_OK;
}

StatusCode lex_require(const LexLine *line, const char *const *required, size_t required_count) {
    for (size_t index = 0; index < required_count; ++index) {
        if (!lex_has(line, required[index])) {
            return ST_BAD_ARG;
        }
    }
    return ST_OK;
}

StatusCode lex_int(const char *text, const char *name, int64_t minimum, int64_t maximum, int64_t *out) {
    char *end = NULL;
    if (text == NULL || text[0] == '\0') {
        return ST_BAD_ARG;
    }
    errno = 0;
    long long parsed = strtoll(text, &end, 10);
    if (end == text || *end != '\0') {
        return ST_BAD_ARG;
    }
    if (errno == ERANGE) {
        if (strcmp(name, "index") == 0 && text[0] != '-') {
            return ST_NOT_FOUND;
        }
        return ST_BAD_ARG;
    }
    if (parsed < minimum) {
        return ST_BAD_ARG;
    }
    if (parsed > maximum) {
        return strcmp(name, "index") == 0 ? ST_NOT_FOUND : ST_BAD_ARG;
    }
    *out = (int64_t)parsed;
    return ST_OK;
}

StatusCode lex_value(const char *text, bool *missing, int64_t *out) {
    char upper[8];
    if (strlen(text) < sizeof(upper)) {
        copy_upper(upper, text);
        if (strcmp(upper, "NA") == 0) {
            *missing = true;
            *out = 0;
            return ST_OK;
        }
    }
    *missing = false;
    return lex_int(text, "value", -1000000000LL, 1000000000LL, out);
}

StatusCode lex_id(const char *text, char *out, size_t capacity) {
    size_t length = strlen(text);
    if (length == 0 || length > P218_MAX_ID || capacity <= length) {
        return ST_BAD_ARG;
    }
    for (size_t index = 0; index < length; ++index) {
        unsigned char ch = (unsigned char)text[index];
        if (!(isalnum(ch) || ch == '_' || ch == '-')) {
            return ST_BAD_ARG;
        }
    }
    memcpy(out, text, length + 1);
    return ST_OK;
}

StatusCode lex_label(const char *text, char *out, size_t capacity) {
    size_t length = strlen(text);
    if (length == 0 || length > P218_MAX_LABEL || capacity <= length) {
        return ST_BAD_ARG;
    }
    for (size_t index = 0; index < length; ++index) {
        if (isspace((unsigned char)text[index]) || text[index] == '=') {
            return ST_BAD_ARG;
        }
    }
    memcpy(out, text, length + 1);
    return ST_OK;
}
