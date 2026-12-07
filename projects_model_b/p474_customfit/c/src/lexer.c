#include "common.h"

static void set_code(ParsedLine *out, const char *code) {
    out->kind = LK_ERROR;
    snprintf(out->code, sizeof(out->code), "%s", code);
}

void lex_parse(const char *text, ParsedLine *out) {
    memset(out, 0, sizeof(*out));
    const char *start = text;
    while (*start != '\0' && isspace((unsigned char)*start)) start++;
    const char *end = start + strlen(start);
    while (end > start && isspace((unsigned char)end[-1])) end--;
    if (start == end) {
        out->kind = LK_BLANK;
        return;
    }
    if ((size_t)(end - start) > MAX_LINE) {
        set_code(out, "SYNTAX");
        return;
    }
    const char *cursor = start;
    while (cursor < end && !isspace((unsigned char)*cursor)) cursor++;
    size_t command_len = (size_t)(cursor - start);
    if (command_len == 0 || command_len >= sizeof(out->command)) {
        set_code(out, "SYNTAX");
        return;
    }
    for (size_t i = 0; i < command_len; ++i) {
        char ch = start[i];
        if (!isalpha((unsigned char)ch)) {
            set_code(out, "SYNTAX");
            return;
        }
        out->command[i] = (char)toupper((unsigned char)ch);
    }
    out->command[command_len] = '\0';
    while (cursor < end) {
        while (cursor < end && isspace((unsigned char)*cursor)) cursor++;
        if (cursor >= end) break;
        const char *token_start = cursor;
        while (cursor < end && !isspace((unsigned char)*cursor)) cursor++;
        size_t token_len = (size_t)(cursor - token_start);
        if (token_len >= 300 || out->n_args >= MAX_ARGS) {
            set_code(out, "SYNTAX");
            return;
        }
        char token[300];
        memcpy(token, token_start, token_len);
        token[token_len] = '\0';
        char *equals = strchr(token, '=');
        if (equals == NULL || equals == token || equals[1] == '\0' || strchr(equals + 1, '=') != NULL) {
            set_code(out, "SYNTAX");
            return;
        }
        *equals = '\0';
        size_t key_len = strlen(token);
        size_t value_len = strlen(equals + 1);
        if (key_len == 0 || key_len >= sizeof(out->args[0].key) ||
            value_len >= sizeof(out->args[0].value)) {
            set_code(out, "SYNTAX");
            return;
        }
        char key[32];
        snprintf(key, sizeof(key), "%s", token);
        for (size_t i = 0; key[i] != '\0'; ++i) key[i] = (char)tolower((unsigned char)key[i]);
        for (int i = 0; i < out->n_args; ++i) {
            if (strcmp(out->args[i].key, key) == 0) {
                set_code(out, "FIELD");
                return;
            }
        }
        snprintf(out->args[out->n_args].key, sizeof(out->args[out->n_args].key), "%s", key);
        snprintf(out->args[out->n_args].value, sizeof(out->args[out->n_args].value),
                 "%s", equals + 1);
        out->n_args++;
    }
    out->kind = LK_COMMAND;
}

const char *lex_arg(const ParsedLine *line, const char *key) {
    for (int i = 0; i < line->n_args; ++i) {
        if (strcmp(line->args[i].key, key) == 0) return line->args[i].value;
    }
    return NULL;
}

bool lex_parse_int(const char *raw, int64_t low, int64_t high, int64_t *value) {
    if (raw == NULL || raw[0] == '\0') return false;
    size_t i = 0;
    bool negative = false;
    if (raw[0] == '-') {
        negative = true;
        i = 1;
    }
    if (raw[i] == '\0') return false;
    int64_t magnitude = 0;
    for (; raw[i] != '\0'; ++i) {
        if (!isdigit((unsigned char)raw[i])) return false;
        int digit = raw[i] - '0';
        if (magnitude > (INT64_MAX - digit) / 10) return false;
        magnitude = magnitude * 10 + digit;
    }
    int64_t result = negative ? -magnitude : magnitude;
    if (result < low || result > high) return false;
    *value = result;
    return true;
}

bool lex_choice(const char *raw, const char *const *choices, int count, char *out, size_t cap) {
    if (raw == NULL) return false;
    size_t len = strlen(raw);
    if (len == 0 || len >= cap) return false;
    for (size_t i = 0; i < len; ++i) out[i] = (char)tolower((unsigned char)raw[i]);
    out[len] = '\0';
    for (int i = 0; i < count; ++i) {
        if (strcmp(out, choices[i]) == 0) return true;
    }
    return false;
}

bool lex_valid_id(const char *raw) {
    if (raw == NULL) return false;
    size_t len = strlen(raw);
    if (len == 0 || len > MAX_ID) return false;
    for (size_t i = 0; i < len; ++i) {
        if (!(isalnum((unsigned char)raw[i]) || raw[i] == '_')) return false;
    }
    return true;
}
