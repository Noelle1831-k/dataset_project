#include "common.h"

static bool lex_word(const char *text) {
    if (text == NULL || *text == '\0') return false;
    for (const unsigned char *p = (const unsigned char *)text; *p; ++p) {
        if (!isalnum(*p) && *p != '_' && *p != '-') return false;
    }
    return true;
}

static bool lex_copy(char *dest, size_t cap, const char *source) {
    size_t length = strlen(source);
    if (length >= cap) return false;
    memcpy(dest, source, length + 1);
    return true;
}

ParsedLine lex_line(const char *line) {
    ParsedLine result = {0};
    char work[1024];
    if (strlen(line) >= sizeof(work)) {
        result.error = "ERR SYNTAX";
        return result;
    }
    strcpy(work, line);
    char *token = strtok(work, " \t\r\n");
    if (token == NULL) return result;
    if (!lex_word(token) || !lex_copy(result.command, sizeof(result.command), token)) {
        result.error = "ERR SYNTAX";
        return result;
    }
    result.has_command = true;
    while ((token = strtok(NULL, " \t\r\n")) != NULL) {
        char *equal = strchr(token, '=');
        if (equal == NULL || strchr(equal + 1, '=') != NULL ||
                result.argc >= MAX_ARGS) {
            result.has_command = false;
            result.error = "ERR SYNTAX";
            return result;
        }
        *equal = '\0';
        const char *key = token;
        const char *value = equal + 1;
        if (!lex_word(key) || !lex_word(value) ||
                !lex_copy(result.args[result.argc].key, sizeof(result.args[0].key), key) ||
                !lex_copy(result.args[result.argc].value, sizeof(result.args[0].value), value)) {
            result.has_command = false;
            result.error = "ERR SYNTAX";
            return result;
        }
        for (int index = 0; index < result.argc; ++index) {
            if (strcmp(result.args[index].key, key) == 0) {
                result.has_command = false;
                result.error = "ERR SYNTAX";
                return result;
            }
        }
        result.argc += 1;
    }
    return result;
}

IntResult lex_int(const ParsedLine *line, const char *key, bool required,
        int64_t fallback, int64_t low, int64_t high) {
    IntResult result = {true, false, fallback, NULL};
    int found = -1;
    for (int index = 0; index < line->argc; ++index) {
        if (strcmp(line->args[index].key, key) == 0) found = index;
    }
    if (found < 0) {
        if (required) { result.ok = false; result.error = "ERR ARG"; }
        return result;
    }
    result.present = true;
    const char *raw = line->args[found].value;
    size_t start = raw[0] == '-' ? 1 : 0;
    if (raw[start] == '\0') { result.ok = false; result.error = "ERR ARG"; return result; }
    for (size_t index = start; raw[index]; ++index) {
        if (!isdigit((unsigned char)raw[index])) {
            result.ok = false; result.error = "ERR ARG"; return result;
        }
    }
    errno = 0;
    char *end = NULL;
    long long value = strtoll(raw, &end, 10);
    if (errno == ERANGE || end == NULL || *end != '\0') {
        result.ok = false; result.error = "ERR RANGE"; return result;
    }
    if (value < low || value > high) {
        result.ok = false; result.error = "ERR RANGE"; return result;
    }
    result.value = (int64_t)value;
    return result;
}

TextResult lex_text(const ParsedLine *line, const char *key, bool required) {
    TextResult result = {true, false, {0}, NULL};
    for (int index = 0; index < line->argc; ++index) {
        if (strcmp(line->args[index].key, key) != 0) continue;
        result.present = true;
        if (!lex_copy(result.value, sizeof(result.value), line->args[index].value)) {
            result.ok = false; result.error = "ERR ARG"; return result;
        }
        return result;
    }
    if (required) { result.ok = false; result.error = "ERR ARG"; }
    return result;
}

const char *chk_args(const ParsedLine *line, const char *const allowed[],
        int allowed_count, const char *const required[], int required_count) {
    for (int index = 0; index < line->argc; ++index) {
        bool known = false;
        for (int slot = 0; slot < allowed_count; ++slot) {
            if (strcmp(line->args[index].key, allowed[slot]) == 0) known = true;
        }
        if (!known) return "ERR ARG";
    }
    for (int slot = 0; slot < required_count; ++slot) {
        bool present = false;
        for (int index = 0; index < line->argc; ++index) {
            if (strcmp(line->args[index].key, required[slot]) == 0) present = true;
        }
        if (!present) return "ERR ARG";
    }
    return NULL;
}
