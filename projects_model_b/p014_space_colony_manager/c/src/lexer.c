#include "common.h"

static char *next_token(char **cursor) {
    while (**cursor != '\0' && isspace((unsigned char)**cursor)) {
        (*cursor)++;
    }
    if (**cursor == '\0') {
        return NULL;
    }
    char *start = *cursor;
    while (**cursor != '\0' && !isspace((unsigned char)**cursor)) {
        (*cursor)++;
    }
    if (**cursor != '\0') {
        **cursor = '\0';
        (*cursor)++;
    }
    return start;
}

bool lex_parse_line(const char *text, LexResult *result) {
    char work[512];
    memset(result, 0, sizeof(*result));
    result->valid = true;
    snprintf(work, sizeof(work), "%s", text);
    char *cursor = work;
    while (*cursor != '\0' && isspace((unsigned char)*cursor)) {
        cursor++;
    }
    if (*cursor == '\0') {
        result->blank = true;
        return true;
    }
    char *token = next_token(&cursor);
    if (token == NULL || strlen(token) >= CMD_TEXT) {
        result->valid = false;
        return false;
    }
    snprintf(result->command, sizeof(result->command), "%s", token);
    lex_upper(result->command);
    while ((token = next_token(&cursor)) != NULL) {
        if (result->argc >= MAX_LEX_ARGS) {
            result->valid = false;
            return false;
        }
        char *equals = strchr(token, '=');
        if (equals == NULL || equals == token || equals[1] == '\0' ||
            strchr(equals + 1, '=') != NULL) {
            result->valid = false;
            return false;
        }
        *equals = '\0';
        const char *key = token;
        const char *value = equals + 1;
        if (strlen(key) >= KIND_TEXT || strlen(value) >= sizeof(result->values[0])) {
            result->valid = false;
            return false;
        }
        snprintf(result->keys[result->argc], sizeof(result->keys[0]), "%s", key);
        lex_lower(result->keys[result->argc]);
        for (int index = 0; index < result->argc; index++) {
            if (strcmp(result->keys[index], result->keys[result->argc]) == 0) {
                result->valid = false;
                return false;
            }
        }
        snprintf(result->values[result->argc], sizeof(result->values[0]), "%s", value);
        result->argc++;
    }
    return result->valid;
}

bool lex_parse_int(const char *text, i64 low, i64 high, i64 *out) {
    if (text == NULL || text[0] == '\0') {
        return false;
    }
    size_t start = 0;
    if (text[0] == '-') {
        start = 1;
    }
    if (text[start] == '\0') {
        return false;
    }
    for (size_t index = start; text[index] != '\0'; index++) {
        if (!isdigit((unsigned char)text[index])) {
            return false;
        }
    }
    char *end = NULL;
    long long value = strtoll(text, &end, 10);
    if (end == NULL || *end != '\0' || value < low || value > high) {
        return false;
    }
    *out = (i64)value;
    return true;
}

bool lex_has(const LexResult *result, const char *key) {
    for (int index = 0; index < result->argc; index++) {
        if (strcmp(result->keys[index], key) == 0) {
            return true;
        }
    }
    return false;
}

const char *lex_value(const LexResult *result, const char *key) {
    for (int index = 0; index < result->argc; index++) {
        if (strcmp(result->keys[index], key) == 0) {
            return result->values[index];
        }
    }
    return NULL;
}

void lex_lower(char *text) {
    for (size_t index = 0; text[index] != '\0'; index++) {
        text[index] = (char)tolower((unsigned char)text[index]);
    }
}

void lex_upper(char *text) {
    for (size_t index = 0; text[index] != '\0'; index++) {
        text[index] = (char)toupper((unsigned char)text[index]);
    }
}
