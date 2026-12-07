#include "common.h"

static const char *skip_space(const char *cursor) {
    while (*cursor != '\0' && isspace((unsigned char)*cursor)) {
        cursor++;
    }
    return cursor;
}

static bool name_char(char ch) {
    unsigned char code = (unsigned char)ch;
    return isupper(code) || isdigit(code) || ch == '_';
}

static bool key_char(char ch) {
    unsigned char code = (unsigned char)ch;
    return isalnum(code) || ch == '_';
}

StatusCode lex_parse(const char *line, ParsedLine *out, bool *blank) {
    /* Parse commands and unique key=value tokens without heap allocation. */
    const char *cursor = skip_space(line);
    memset(out, 0, sizeof(*out));
    *blank = false;
    if (*cursor == '\0') {
        *blank = true;
        return ST_OK;
    }
    const char *start = cursor;
    while (*cursor != '\0' && !isspace((unsigned char)*cursor)) {
        cursor++;
    }
    size_t command_len = (size_t)(cursor - start);
    if (command_len == 0 || command_len >= sizeof(out->command)) {
        return ST_SYNTAX;
    }
    for (size_t index = 0; index < command_len; index++) {
        if (!name_char(start[index])) {
            return ST_SYNTAX;
        }
    }
    memcpy(out->command, start, command_len);
    out->command[command_len] = '\0';
    while (true) {
        cursor = skip_space(cursor);
        if (*cursor == '\0') {
            break;
        }
        start = cursor;
        while (*cursor != '\0' && !isspace((unsigned char)*cursor)) {
            cursor++;
        }
        size_t token_len = (size_t)(cursor - start);
        size_t marker = token_len;
        size_t equals = 0;
        for (size_t index = 0; index < token_len; index++) {
            if (start[index] == '=') {
                if (equals == 0) {
                    marker = index;
                }
                equals++;
            }
        }
        if (equals != 1 || marker == 0 || marker + 1 == token_len) {
            return ST_SYNTAX;
        }
        if (out->count >= MAX_ARGS || marker >= KEY_LEN ||
            token_len - marker - 1 >= VALUE_LEN) {
            return ST_SYNTAX;
        }
        for (size_t index = 0; index < marker; index++) {
            if (!key_char(start[index])) {
                return ST_SYNTAX;
            }
        }
        memcpy(out->keys[out->count], start, marker);
        out->keys[out->count][marker] = '\0';
        size_t value_len = token_len - marker - 1;
        memcpy(out->values[out->count], start + marker + 1, value_len);
        out->values[out->count][value_len] = '\0';
        for (int index = 0; index < out->count; index++) {
            if (strcmp(out->keys[index], out->keys[out->count]) == 0) {
                return ST_SYNTAX;
            }
        }
        out->count++;
    }
    return ST_OK;
}

int64_t lex_int(const char *text, StatusCode *status) {
    /* Strict decimal syntax and a one-billion bound preserve language parity. */
    const char *cursor = text;
    bool negative = false;
    int64_t value = 0;
    *status = ST_BAD_ARG;
    if (*cursor == '-') {
        negative = true;
        cursor++;
    }
    if (*cursor == '\0') {
        return 0;
    }
    while (*cursor != '\0') {
        if (!isdigit((unsigned char)*cursor)) {
            return 0;
        }
        value = value * 10 + (int64_t)(*cursor - '0');
        if (value > 1000000000) {
            return 0;
        }
        cursor++;
    }
    if (negative) {
        value = -value;
    }
    *status = ST_OK;
    return value;
}

StatusCode lex_id(const char *text, size_t maximum, char *out) {
    /* Entity identifiers are bounded printable words with safe punctuation. */
    size_t length = strlen(text);
    if (length == 0 || length > maximum) {
        return ST_BAD_ARG;
    }
    for (size_t index = 0; index < length; index++) {
        unsigned char code = (unsigned char)text[index];
        if (!isalnum(code) && text[index] != '_' && text[index] != '-') {
            return ST_BAD_ARG;
        }
    }
    snprintf(out, MAX_ID, "%s", text);
    return ST_OK;
}

const char *lex_get(const ParsedLine *line, const char *key) {
    for (int index = 0; index < line->count; index++) {
        if (strcmp(line->keys[index], key) == 0) {
            return line->values[index];
        }
    }
    return NULL;
}

StatusCode lex_require(const ParsedLine *line, const char *const required[], int required_count,
                       const char *const optional[], int optional_count) {
    /* Missing keys and unknown keys both fail before command-specific work. */
    for (int index = 0; index < required_count; index++) {
        if (lex_get(line, required[index]) == NULL) {
            return ST_SYNTAX;
        }
    }
    for (int index = 0; index < line->count; index++) {
        bool allowed = false;
        for (int req = 0; req < required_count; req++) {
            if (strcmp(line->keys[index], required[req]) == 0) {
                allowed = true;
            }
        }
        for (int opt = 0; opt < optional_count; opt++) {
            if (strcmp(line->keys[index], optional[opt]) == 0) {
                allowed = true;
            }
        }
        if (!allowed) {
            return ST_SYNTAX;
        }
    }
    return ST_OK;
}
