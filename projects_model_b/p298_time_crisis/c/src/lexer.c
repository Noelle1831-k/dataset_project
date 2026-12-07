#include "common.h"

static void lower_copy(char *dst, size_t capacity, const char *src) {
    size_t index = 0;
    while (src[index] != '\0' && index + 1 < capacity) {
        dst[index] = (char)tolower((unsigned char)src[index]);
        index++;
    }
    dst[index] = '\0';
}

StatusCode lex_parse_line(const char *line, Command *command, bool *is_blank) {
    *is_blank = true;
    command->verb[0] = '\0';
    command->argc = 0;
    size_t length = strlen(line);
    char *copy = (char *)malloc(length + 1);
    if (copy == NULL) return ST_CAPACITY;
    strcpy(copy, line);
    char *token = strtok(copy, " \t\r\n");
    if (token == NULL) {
        free(copy);
        return ST_OK;
    }
    *is_blank = false;
    size_t index = 0;
    while (token[index] != '\0' && index + 1 < VERB_CAP) {
        command->verb[index] = (char)toupper((unsigned char)token[index]);
        index++;
    }
    command->verb[index] = '\0';
    while ((token = strtok(NULL, " \t\r\n")) != NULL) {
        if (command->argc >= MAX_ARGS) {
            free(copy);
            return ST_SYNTAX;
        }
        char *equals = strchr(token, '=');
        if (equals == NULL || equals == token || equals[1] == '\0') {
            free(copy);
            return ST_SYNTAX;
        }
        *equals = '\0';
        const char *key = token;
        const char *value = equals + 1;
        size_t key_length = strlen(key);
        if (key_length == 0 || key_length >= KEY_CAP) {
            free(copy);
            return ST_SYNTAX;
        }
        char lower_key[KEY_CAP];
        lower_copy(lower_key, sizeof(lower_key), key);
        for (size_t pos = 0; pos < key_length; pos++) {
            if (!(lower_key[pos] >= 'a' && lower_key[pos] <= 'z') && lower_key[pos] != '_') {
                free(copy);
                return ST_SYNTAX;
            }
        }
        if (strlen(value) >= VALUE_CAP) {
            free(copy);
            return ST_BAD_ARG;
        }
        bool duplicate = false;
        for (int pos = 0; pos < command->argc; pos++) {
            if (strcmp(command->args[pos].key, lower_key) == 0) duplicate = true;
        }
        if (duplicate) {
            free(copy);
            return ST_SYNTAX;
        }
        strcpy(command->args[command->argc].key, lower_key);
        strcpy(command->args[command->argc].value, value);
        command->argc++;
    }
    free(copy);
    return ST_OK;
}

bool lex_has(const Command *command, const char *key) {
    for (int index = 0; index < command->argc; index++) {
        if (strcmp(command->args[index].key, key) == 0) return true;
    }
    return false;
}

StatusCode lex_check_keys(const Command *command,
                          const char *const *allowed, int allowed_count,
                          const char *const *required, int required_count) {
    for (int index = 0; index < command->argc; index++) {
        bool known = false;
        for (int pos = 0; pos < allowed_count; pos++) {
            if (strcmp(command->args[index].key, allowed[pos]) == 0) known = true;
        }
        if (!known) return ST_SYNTAX;
    }
    for (int pos = 0; pos < required_count; pos++) {
        if (!lex_has(command, required[pos])) return ST_SYNTAX;
    }
    return ST_OK;
}

static const char *lex_value(const Command *command, const char *key) {
    for (int index = 0; index < command->argc; index++) {
        if (strcmp(command->args[index].key, key) == 0) return command->args[index].value;
    }
    return NULL;
}

StatusCode lex_read_int(const Command *command, const char *key,
                        int64_t low, int64_t high, int64_t *out) {
    const char *raw = lex_value(command, key);
    if (raw == NULL) return ST_SYNTAX;
    size_t length = strlen(raw);
    if (length == 0 || length > 18) return ST_BAD_ARG;
    for (size_t index = 0; index < length; index++) {
        if (!isdigit((unsigned char)raw[index])) return ST_BAD_ARG;
    }
    int64_t value = (int64_t)strtoll(raw, NULL, 10);
    if (value < low || value > high) return ST_BAD_ARG;
    *out = value;
    return ST_OK;
}

StatusCode lex_read_opt_int(const Command *command, const char *key,
                            int64_t low, int64_t high, int64_t *out, bool *present) {
    *present = lex_has(command, key);
    if (!*present) return ST_OK;
    return lex_read_int(command, key, low, high, out);
}

StatusCode lex_read_token(const Command *command, const char *key, bool upper, bool lower,
                          char *out, size_t capacity) {
    const char *raw = lex_value(command, key);
    if (raw == NULL) return ST_SYNTAX;
    size_t length = strlen(raw);
    if (length == 0 || length > 24 || capacity <= length) return ST_BAD_ARG;
    for (size_t index = 0; index < length; index++) {
        if (!isalnum((unsigned char)raw[index]) && raw[index] != '_' && raw[index] != '-') {
            return ST_BAD_ARG;
        }
    }
    for (size_t index = 0; index < length; index++) {
        char value = raw[index];
        if (upper) value = (char)toupper((unsigned char)value);
        if (lower) value = (char)tolower((unsigned char)value);
        out[index] = value;
    }
    out[length] = '\0';
    return ST_OK;
}

StatusCode lex_read_opt_token(const Command *command, const char *key, bool lower,
                              char *out, size_t capacity, bool *present) {
    *present = lex_has(command, key);
    if (!*present) return ST_OK;
    return lex_read_token(command, key, false, lower, out, capacity);
}

StatusCode lex_read_choice(const Command *command, const char *key,
                           const char *const *choices, int choice_count,
                           char *out, size_t capacity) {
    StatusCode status = lex_read_token(command, key, false, true, out, capacity);
    if (status != ST_OK) return status;
    for (int index = 0; index < choice_count; index++) {
        if (strcmp(out, choices[index]) == 0) return ST_OK;
    }
    return ST_BAD_ARG;
}

StatusCode lex_read_opt_choice(const Command *command, const char *key,
                               const char *const *choices, int choice_count,
                               char *out, size_t capacity, bool *present) {
    *present = lex_has(command, key);
    if (!*present) return ST_OK;
    return lex_read_choice(command, key, choices, choice_count, out, capacity);
}

const char *lex_status_text(StatusCode status) {
    switch (status) {
        case ST_OK: return "OK";
        case ST_BAD_ARG: return "BAD_ARG";
        case ST_NOT_FOUND: return "NOT_FOUND";
        case ST_EMPTY: return "EMPTY_JOURNAL";
        case ST_SYNTAX: return "SYNTAX";
        case ST_DUPLICATE: return "DUPLICATE";
        case ST_NO_AMMO: return "NO_AMMO";
        case ST_UNKNOWN: return "UNKNOWN_COMMAND";
        case ST_CAPACITY: return "CAPACITY";
        default: return "BAD_ARG";
    }
}
