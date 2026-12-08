#include "common.h"

static const char *fault_names[] = {
    "OK", "SYNTAX", "ARG", "INIT", "DUP", "NOT_FOUND", "CAPACITY",
    "STATE", "FULL", "DONE", "RANGE", "CMD", "INTERNAL"
};

const char *lex_fault_name(FaultCode code) {
    if ((int)code < 0 || code > FC_INTERNAL) {
        return "INTERNAL";
    }
    return fault_names[(int)code];
}

StatusCode lex_decode_i64(const char *text, int64_t *value) {
    int sign = 1;
    size_t index = 0;
    int64_t result = 0;
    if (text == NULL || *text == '\0') {
        return ST_BAD_ARG;
    }
    if (text[0] == '+' || text[0] == '-') {
        if (text[0] == '-') {
            sign = -1;
        }
        index = 1;
    }
    if (text[index] == '\0') {
        return ST_BAD_ARG;
    }
    for (; text[index] != '\0'; ++index) {
        unsigned char ch = (unsigned char)text[index];
        if (!isdigit(ch)) {
            return ST_BAD_ARG;
        }
        result = result * 10 + (int64_t)(ch - '0');
        if (result > 1000000000LL) {
            return ST_BAD_ARG;
        }
    }
    *value = (int64_t)sign * result;
    return ST_OK;
}

FaultCode lex_parse_line(const char *raw, Command *command, bool *blank) {
    char line[1024];
    char token[64];
    const char *start;
    const char *end;
    size_t length;
    int parts = 0;
    *blank = false;
    command->argc = 0;
    command->verb[0] = '\0';
    start = raw;
    while (*start != '\0' && isspace((unsigned char)*start)) {
        ++start;
    }
    end = start + strlen(start);
    while (end > start && isspace((unsigned char)end[-1])) {
        --end;
    }
    if (start == end) {
        *blank = true;
        return FC_NONE;
    }
    length = (size_t)(end - start);
    if (length >= sizeof(line)) {
        return FC_SYNTAX;
    }
    memcpy(line, start, length);
    line[length] = '\0';
    start = line;
    while (*start != '\0') {
        while (*start != '\0' && isspace((unsigned char)*start)) {
            ++start;
        }
        if (*start == '\0') {
            break;
        }
        end = start;
        while (*end != '\0' && !isspace((unsigned char)*end)) {
            ++end;
        }
        length = (size_t)(end - start);
        if (length == 0 || length >= sizeof(token)) {
            return FC_SYNTAX;
        }
        memcpy(token, start, length);
        token[length] = '\0';
        ++parts;
        if (parts > 9) {
            return FC_SYNTAX;
        }
        if (parts == 1) {
            strncpy(command->verb, token, sizeof(command->verb) - 1);
            command->verb[sizeof(command->verb) - 1] = '\0';
        } else {
            char *equals = strchr(token, '=');
            size_t key_length;
            size_t value_length;
            int index;
            if (equals == NULL) {
                return FC_SYNTAX;
            }
            key_length = (size_t)(equals - token);
            value_length = strlen(equals + 1);
            if (key_length == 0 || value_length == 0 || key_length >= 16 ||
                value_length >= 48 || command->argc >= MAX_ARGS) {
                return FC_ARG;
            }
            for (index = 0; index < command->argc; ++index) {
                if (strncmp(command->keys[index], token, key_length) == 0 &&
                    command->keys[index][key_length] == '\0') {
                    return FC_ARG;
                }
            }
            memcpy(command->keys[command->argc], token, key_length);
            command->keys[command->argc][key_length] = '\0';
            memcpy(command->values[command->argc], equals + 1, value_length);
            command->values[command->argc][value_length] = '\0';
            ++command->argc;
        }
        start = end;
    }
    return FC_NONE;
}

bool lex_has_key(const Command *command, const char *key) {
    int index;
    for (index = 0; index < command->argc; ++index) {
        if (strcmp(command->keys[index], key) == 0) {
            return true;
        }
    }
    return false;
}

const char *lex_get_value(const Command *command, const char *key,
                          const char *fallback) {
    int index;
    for (index = 0; index < command->argc; ++index) {
        if (strcmp(command->keys[index], key) == 0) {
            return command->values[index];
        }
    }
    return fallback;
}

FaultCode lex_require_keys(const Command *command,
                           const char *const allowed[], int allowed_count,
                           const char *const required[], int required_count) {
    int index;
    int item;
    for (index = 0; index < command->argc; ++index) {
        bool known = false;
        for (item = 0; item < allowed_count; ++item) {
            if (strcmp(command->keys[index], allowed[item]) == 0) {
                known = true;
                break;
            }
        }
        if (!known) {
            return FC_ARG;
        }
    }
    for (item = 0; item < required_count; ++item) {
        if (!lex_has_key(command, required[item])) {
            return FC_ARG;
        }
    }
    return FC_NONE;
}
