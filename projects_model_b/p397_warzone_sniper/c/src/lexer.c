#include "common.h"

static void lex_fail(char *err, size_t cap, const char *code) {
    snprintf(err, cap, "%s", code);
}

StatusCode lex_parse_line(const char *raw, LexLine *line, char *err, size_t err_cap) {
    char buffer[SNIPER_LINE_MAX + 1];
    char *tokens[9];
    int token_count = 0;
    const size_t length = strlen(raw);
    if (length > SNIPER_LINE_MAX) {
        lex_fail(err, err_cap, "BAD_SYNTAX");
        return ST_BAD_ARG;
    }
    memcpy(buffer, raw, length + 1);
    char *cursor = buffer;
    while (*cursor != '\0' && isspace((unsigned char)*cursor)) {
        ++cursor;
    }
    while (*cursor != '\0') {
        if (token_count >= 9) {
            lex_fail(err, err_cap, "BAD_SYNTAX");
            return ST_BAD_ARG;
        }
        tokens[token_count++] = cursor;
        while (*cursor != '\0' && !isspace((unsigned char)*cursor)) {
            ++cursor;
        }
        if (*cursor != '\0') {
            *cursor = '\0';
            ++cursor;
            while (*cursor != '\0' && isspace((unsigned char)*cursor)) {
                ++cursor;
            }
        }
    }
    if (token_count == 0) {
        return ST_EMPTY;
    }
    if (strlen(tokens[0]) > 15) {
        lex_fail(err, err_cap, "BAD_SYNTAX");
        return ST_BAD_ARG;
    }
    for (size_t index = 0; tokens[0][index] != '\0'; ++index) {
        if (!isalnum((unsigned char)tokens[0][index])) {
            lex_fail(err, err_cap, "BAD_SYNTAX");
            return ST_BAD_ARG;
        }
        line->command[index] = (char)toupper((unsigned char)tokens[0][index]);
    }
    line->command[strlen(tokens[0])] = '\0';
    line->argc = token_count - 1;
    if (line->argc > SNIPER_ARG_MAX) {
        lex_fail(err, err_cap, "BAD_SYNTAX");
        return ST_BAD_ARG;
    }
    for (int index = 0; index < line->argc; ++index) {
        char *token = tokens[index + 1];
        char *equals = strchr(token, '=');
        if (equals == NULL || equals == token || equals[1] == '\0' ||
            strchr(equals + 1, '=') != NULL) {
            lex_fail(err, err_cap, "BAD_SYNTAX");
            return ST_BAD_ARG;
        }
        const size_t key_length = (size_t)(equals - token);
        const size_t value_length = strlen(equals + 1);
        if (key_length > ARG_KEY_MAX || value_length > ARG_VALUE_MAX) {
            lex_fail(err, err_cap, "BAD_SYNTAX");
            return ST_BAD_ARG;
        }
        for (size_t pos = 0; pos < key_length; ++pos) {
            const char letter = (char)tolower((unsigned char)token[pos]);
            if (!((letter >= 'a' && letter <= 'z') || letter == '_')) {
                lex_fail(err, err_cap, "BAD_SYNTAX");
                return ST_BAD_ARG;
            }
            line->args[index].key[pos] = letter;
        }
        line->args[index].key[key_length] = '\0';
        snprintf(line->args[index].value, sizeof(line->args[index].value), "%s",
                 equals + 1);
        for (int prior = 0; prior < index; ++prior) {
            if (strcmp(line->args[prior].key, line->args[index].key) == 0) {
                lex_fail(err, err_cap, "BAD_SYNTAX");
                return ST_BAD_ARG;
            }
        }
    }
    return ST_OK;
}

StatusCode lex_parse_integer(const char *text, int64_t *value, char *err, size_t err_cap) {
    const size_t length = strlen(text);
    if (length == 0 || length > 18) {
        lex_fail(err, err_cap, "BAD_VALUE");
        return ST_BAD_ARG;
    }
    size_t index = 0;
    bool negative = false;
    if (text[0] == '-') {
        negative = true;
        index = 1;
    }
    if (index >= length) {
        lex_fail(err, err_cap, "BAD_VALUE");
        return ST_BAD_ARG;
    }
    int64_t number = 0;
    for (; index < length; ++index) {
        if (text[index] < '0' || text[index] > '9') {
            lex_fail(err, err_cap, "BAD_VALUE");
            return ST_BAD_ARG;
        }
        number = number * 10 + (int64_t)(text[index] - '0');
    }
    *value = negative ? -number : number;
    return ST_OK;
}

const char *lex_find(const LexLine *line, const char *key) {
    for (int index = 0; index < line->argc; ++index) {
        if (strcmp(line->args[index].key, key) == 0) {
            return line->args[index].value;
        }
    }
    return NULL;
}

StatusCode lex_require_int(const LexLine *line, const char *key, int64_t low,
                           int64_t high, int64_t *value, char *err, size_t err_cap) {
    const char *text = lex_find(line, key);
    if (text == NULL) {
        lex_fail(err, err_cap, "BAD_ARG");
        return ST_BAD_ARG;
    }
    if (lex_parse_integer(text, value, err, err_cap) != ST_OK) {
        return ST_BAD_ARG;
    }
    if (*value < low || *value > high) {
        lex_fail(err, err_cap, "BAD_VALUE");
        return ST_BAD_ARG;
    }
    return ST_OK;
}

StatusCode lex_optional_int(const LexLine *line, const char *key, int64_t low,
                            int64_t high, int64_t fallback, int64_t *value,
                            char *err, size_t err_cap) {
    const char *text = lex_find(line, key);
    if (text == NULL) {
        *value = fallback;
        return ST_OK;
    }
    if (lex_parse_integer(text, value, err, err_cap) != ST_OK) {
        return ST_BAD_ARG;
    }
    if (*value < low || *value > high) {
        lex_fail(err, err_cap, "BAD_VALUE");
        return ST_BAD_ARG;
    }
    return ST_OK;
}

StatusCode lex_require_text(const LexLine *line, const char *key, size_t limit,
                            const char **value, char *err, size_t err_cap) {
    const char *text = lex_find(line, key);
    if (text == NULL || text[0] == '\0' || strlen(text) > limit) {
        lex_fail(err, err_cap, "BAD_ARG");
        return ST_BAD_ARG;
    }
    *value = text;
    return ST_OK;
}

StatusCode lex_optional_text(const LexLine *line, const char *key,
                             const char *fallback, size_t limit,
                             const char **value, char *err, size_t err_cap) {
    const char *text = lex_find(line, key);
    if (text == NULL) {
        *value = fallback;
        return ST_OK;
    }
    if (text[0] == '\0' || strlen(text) > limit) {
        lex_fail(err, err_cap, "BAD_ARG");
        return ST_BAD_ARG;
    }
    *value = text;
    return ST_OK;
}

StatusCode lex_ensure_keys(const LexLine *line, const char *const *allowed, int count,
                           char *err, size_t err_cap) {
    for (int index = 0; index < line->argc; ++index) {
        bool known = false;
        for (int slot = 0; slot < count; ++slot) {
            if (strcmp(line->args[index].key, allowed[slot]) == 0) {
                known = true;
                break;
            }
        }
        if (!known) {
            lex_fail(err, err_cap, "BAD_ARG");
            return ST_BAD_ARG;
        }
    }
    return ST_OK;
}

StatusCode lex_require_no_args(const LexLine *line, char *err, size_t err_cap) {
    if (line->argc != 0) {
        lex_fail(err, err_cap, "BAD_ARG");
        return ST_BAD_ARG;
    }
    return ST_OK;
}
