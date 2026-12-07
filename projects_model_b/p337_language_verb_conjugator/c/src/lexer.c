#include "common.h"

static void trim_text(char *text) {
    size_t start = 0;
    size_t length = strlen(text);
    while (start < length && isspace((unsigned char)text[start])) start++;
    while (length > start && isspace((unsigned char)text[length - 1])) length--;
    memmove(text, text + start, length - start);
    text[length - start] = '\0';
}

int lex_tokenize(const char *line, Parsed *out) {
    char work[LEX_MAX_LINE + 1];
    char *token;
    size_t size = strlen(line);
    if (size > LEX_MAX_LINE) return ST_SYNTAX;
    for (size_t i = 0; i < size; ++i) {
        if ((unsigned char)line[i] > 127) return ST_SYNTAX;
    }
    memcpy(work, line, size + 1);
    trim_text(work);
    if (work[0] == '\0') return ST_SYNTAX;
    out->count = 0;
    token = strtok(work, " \t\r\n");
    if (token == NULL || strlen(token) >= sizeof(out->command)) return ST_SYNTAX;
    snprintf(out->command, sizeof(out->command), "%s", token);
    for (size_t i = 0; out->command[i] != '\0'; ++i) {
        out->command[i] = (char)toupper((unsigned char)out->command[i]);
    }
    while ((token = strtok(NULL, " \t\r\n")) != NULL) {
        char *equals = strchr(token, '=');
        if (equals == NULL || equals == token || equals[1] == '\0' ||
            strchr(equals + 1, '=') != NULL || out->count >= LEX_MAX_TOKENS) {
            return ST_SYNTAX;
        }
        *equals = '\0';
        if (strlen(token) >= sizeof(out->keys[0]) ||
            strlen(equals + 1) >= sizeof(out->values[0])) return ST_SYNTAX;
        for (int i = 0; i < out->count; ++i) {
            if (strcmp(out->keys[i], token) == 0) return ST_SYNTAX;
        }
        snprintf(out->keys[out->count], sizeof(out->keys[0]), "%s", token);
        snprintf(out->values[out->count], sizeof(out->values[0]), "%s", equals + 1);
        out->count++;
    }
    return ST_OK;
}

int lex_require(const Parsed *input, const char *const *names, int count) {
    if (input->count != count) return ST_BAD_ARG;
    for (int i = 0; i < count; ++i) {
        bool found = false;
        for (int j = 0; j < input->count; ++j) {
            if (strcmp(input->keys[j], names[i]) == 0) found = true;
        }
        if (!found) return ST_BAD_ARG;
    }
    return ST_OK;
}

const char *lex_value(const Parsed *input, const char *key) {
    for (int i = 0; i < input->count; ++i) {
        if (strcmp(input->keys[i], key) == 0) return input->values[i];
    }
    return NULL;
}

int lex_int(const Parsed *input, const char *key, int low, int high, int *out) {
    const char *raw = lex_value(input, key);
    if (raw == NULL || raw[0] == '\0' || raw[0] == '+') return ST_BAD_ARG;
    const char *cursor = raw + (raw[0] == '-');
    if (*cursor == '\0') return ST_BAD_ARG;
    for (; *cursor != '\0'; ++cursor) {
        if (!isdigit((unsigned char)*cursor)) return ST_BAD_ARG;
    }
    char *end = NULL;
    long long value = strtoll(raw, &end, 10);
    if (end == NULL || *end != '\0' || value < low || value > high) return ST_BAD_ARG;
    *out = (int)value;
    return ST_OK;
}

bool lex_valid_id(const char *value) {
    size_t size = strlen(value);
    if (size < 1 || size > 12) return false;
    for (size_t i = 0; i < size; ++i) {
        if ((unsigned char)value[i] > 127 || !isalnum((unsigned char)value[i])) return false;
    }
    return true;
}

bool lex_valid_word(const char *value, size_t minimum) {
    size_t size = strlen(value);
    if (size < minimum || size > 20) return false;
    for (size_t i = 0; i < size; ++i) {
        if (value[i] < 'a' || value[i] > 'z') return false;
    }
    return true;
}

const char *lex_status(StatusCode status) {
    if (status == ST_SYNTAX) return "SYNTAX";
    if (status == ST_NOT_FOUND) return "NOT_FOUND";
    if (status == ST_EMPTY) return "EMPTY";
    if (status == ST_DUPLICATE) return "DUPLICATE";
    return "ARG";
}
