#include "common.h"

#define MAX_TOKENS 12
#define TOKEN_SIZE 64

static int split_tokens(const char *line, char tokens[][TOKEN_SIZE]) {
    int count = 0;
    const char *cursor = line;
    while (*cursor != '\0') {
        while (*cursor != '\0' && isspace((unsigned char)*cursor)) cursor++;
        if (*cursor == '\0') break;
        if (count == MAX_TOKENS + 1) return count;
        int length = 0;
        while (*cursor != '\0' && !isspace((unsigned char)*cursor)) {
            if (length < TOKEN_SIZE - 1) tokens[count][length++] = *cursor;
            cursor++;
        }
        tokens[count][length] = '\0';
        count++;
    }
    return count;
}

StatusCode lex_parse_line(const char *line, CommandLine *command) {
    char tokens[MAX_TOKENS + 1][TOKEN_SIZE];
    int count = split_tokens(line, tokens);
    if (count == 0) return ST_EMPTY;
    if (count > MAX_TOKENS) return ST_SYNTAX;
    size_t verb_len = strlen(tokens[0]);
    if (verb_len == 0 || verb_len >= sizeof(command->verb)) return ST_SYNTAX;
    for (size_t i = 0; i < verb_len; i++) {
        if (!isalpha((unsigned char)tokens[0][i])) return ST_SYNTAX;
        command->verb[i] = (char)toupper((unsigned char)tokens[0][i]);
    }
    command->verb[verb_len] = '\0';
    command->argc = 0;
    for (int i = 1; i < count; i++) {
        char *equals = strchr(tokens[i], '=');
        if (equals == NULL || equals == tokens[i] || equals[1] == '\0') return ST_SYNTAX;
        size_t key_len = (size_t)(equals - tokens[i]);
        if (key_len >= sizeof(command->args[0].key)) return ST_SYNTAX;
        size_t value_len = strlen(equals + 1);
        if (value_len >= sizeof(command->args[0].value)) return ST_SYNTAX;
        for (int previous = 0; previous < command->argc; previous++) {
            if (strncmp(command->args[previous].key, tokens[i], key_len) == 0 &&
                command->args[previous].key[key_len] == '\0') {
                return ST_SYNTAX;
            }
        }
        memcpy(command->args[command->argc].key, tokens[i], key_len);
        command->args[command->argc].key[key_len] = '\0';
        memcpy(command->args[command->argc].value, equals + 1, value_len + 1);
        command->argc++;
    }
    return ST_OK;
}

bool lex_parse_int(const char *value, int64_t low, int64_t high, int64_t *out) {
    if (value == NULL || *value == '\0' || strlen(value) > 9) return false;
    int64_t number = 0;
    for (const char *cursor = value; *cursor != '\0'; cursor++) {
        if (!isdigit((unsigned char)*cursor)) return false;
        number = number * 10 + (*cursor - '0');
    }
    if (number < low || number > high) return false;
    *out = number;
    return true;
}

bool lex_valid_id(const char *value, char *out, size_t size) {
    if (value == NULL) return false;
    size_t length = strlen(value);
    if (length < 1 || length > 12 || length + 1 > size) return false;
    for (size_t i = 0; i < length; i++) {
        if (!isalnum((unsigned char)value[i])) return false;
        out[i] = (char)toupper((unsigned char)value[i]);
    }
    out[length] = '\0';
    return true;
}

bool lex_choice(const char *value, const char *const *allowed, int count,
                char *out, size_t size) {
    if (value == NULL) return false;
    size_t length = strlen(value);
    if (length == 0 || length + 1 > size) return false;
    for (size_t i = 0; i < length; i++) out[i] = (char)toupper((unsigned char)value[i]);
    out[length] = '\0';
    for (int i = 0; i < count; i++) {
        if (strcmp(out, allowed[i]) == 0) return true;
    }
    return false;
}

const char *lex_value(const CommandLine *command, const char *key) {
    for (int i = 0; i < command->argc; i++) {
        if (strcmp(command->args[i].key, key) == 0) return command->args[i].value;
    }
    return NULL;
}

bool lex_require(const CommandLine *command, const char *const *required, int req_count,
                 const char *const *optional, int opt_count) {
    for (int i = 0; i < req_count; i++) {
        if (lex_value(command, required[i]) == NULL) return false;
    }
    for (int i = 0; i < command->argc; i++) {
        bool accepted = false;
        for (int j = 0; j < req_count; j++) {
            if (strcmp(command->args[i].key, required[j]) == 0) accepted = true;
        }
        for (int j = 0; j < opt_count; j++) {
            if (strcmp(command->args[i].key, optional[j]) == 0) accepted = true;
        }
        if (!accepted) return false;
    }
    return true;
}

const char *lex_status_name(StatusCode status) {
    switch (status) {
        case ST_BAD_ARG: return "ARG";
        case ST_NOT_FOUND: return "NOT_FOUND";
        case ST_EMPTY: return "EMPTY";
        case ST_EXISTS: return "EXISTS";
        case ST_SYNTAX: return "SYNTAX";
        case ST_UNKNOWN: return "UNKNOWN";
        default: return "OK";
    }
}
