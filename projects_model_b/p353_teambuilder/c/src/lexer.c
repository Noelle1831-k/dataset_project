#include "common.h"

static bool lex_space(char ch) {
    return ch == ' ' || ch == '\t' || ch == '\n' || ch == '\r' ||
           ch == '\v' || ch == '\f';
}

static bool lex_alpha(char ch) {
    return (ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z');
}

static bool lex_digit(char ch) {
    return ch >= '0' && ch <= '9';
}

const char *lex_status_code(StatusCode status) {
    switch (status) {
        case ST_SYNTAX: return "SYNTAX";
        case ST_BAD_ARG: return "ARG";
        case ST_CONFLICT: return "CONFLICT";
        case ST_NOT_FOUND: return "NOT_FOUND";
        case ST_BUDGET: return "BUDGET";
        case ST_EMPTY: return "EMPTY";
        default: return "OK";
    }
}

const char *lex_arg(const CommandLine *command, const char *key) {
    int index = 0;
    for (; index < command->argc; ++index) {
        if (strcmp(command->args[index].key, key) == 0) {
            return command->args[index].value;
        }
    }
    return NULL;
}

StatusCode lex_line(const char *line, CommandLine *command) {
    command->argc = 0;
    command->verb[0] = '\0';
    size_t first = 0;
    size_t end = strlen(line);
    while (first < end && lex_space(line[first])) {
        ++first;
    }
    while (end > first && lex_space(line[end - 1])) {
        --end;
    }
    if (first == end) {
        return ST_OK;
    }
    size_t cursor = first;
    bool first_token = true;
    while (cursor < end) {
        while (cursor < end && lex_space(line[cursor])) {
            ++cursor;
        }
        if (cursor == end) {
            break;
        }
        size_t begin = cursor;
        while (cursor < end && !lex_space(line[cursor])) {
            ++cursor;
        }
        size_t length = cursor - begin;
        if (length == 0 || length >= TB_VALUE_CAP) {
            return ST_SYNTAX;
        }
        char token[TB_VALUE_CAP];
        memcpy(token, line + begin, length);
        token[length] = '\0';
        if (first_token) {
            if (length > 15) {
                return ST_SYNTAX;
            }
            for (size_t i = 0; i < length; ++i) {
                if (!lex_alpha(token[i])) {
                    return ST_SYNTAX;
                }
            }
            for (size_t i = 0; i < length; ++i) {
                command->verb[i] = (char)toupper((unsigned char)token[i]);
            }
            command->verb[length] = '\0';
            first_token = false;
            continue;
        }
        char *equal = strchr(token, '=');
        if (equal == NULL || equal == token || equal[1] == '\0') {
            return ST_SYNTAX;
        }
        size_t key_length = (size_t)(equal - token);
        size_t value_length = length - key_length - 1;
        if (key_length == 0 || key_length >= TB_KEY_CAP ||
            value_length == 0 || value_length >= TB_VALUE_CAP) {
            return ST_SYNTAX;
        }
        if (token[0] < 'a' || token[0] > 'z') {
            return ST_SYNTAX;
        }
        for (size_t i = 0; i < key_length; ++i) {
            char ch = token[i];
            if (!(lex_alpha(ch) || lex_digit(ch) || ch == '_') ||
                (ch >= 'A' && ch <= 'Z')) {
                return ST_SYNTAX;
            }
        }
        if (command->argc >= TB_MAX_ARGS) {
            return ST_SYNTAX;
        }
        for (int i = 0; i < command->argc; ++i) {
            if (strlen(command->args[i].key) == key_length &&
                strncmp(command->args[i].key, token, key_length) == 0) {
                return ST_SYNTAX;
            }
        }
        ArgPair *pair = &command->args[command->argc];
        memcpy(pair->key, token, key_length);
        pair->key[key_length] = '\0';
        memcpy(pair->value, equal + 1, value_length);
        pair->value[value_length] = '\0';
        command->argc += 1;
    }
    return ST_OK;
}

static StatusCode lex_parse_integer(const char *text, int64_t *out) {
    size_t length = strlen(text);
    if (length == 0 || length > 18) {
        return ST_BAD_ARG;
    }
    bool negative = text[0] == '-';
    size_t start = negative ? 1 : 0;
    if (start == length) {
        return ST_BAD_ARG;
    }
    int64_t value = 0;
    for (size_t i = start; i < length; ++i) {
        if (!lex_digit(text[i])) {
            return ST_BAD_ARG;
        }
        value = value * 10 + (text[i] - '0');
    }
    *out = negative ? -value : value;
    return ST_OK;
}

StatusCode lex_decode_int(const CommandLine *command, const char *key,
                          bool required, int64_t fallback, int64_t low,
                          int64_t high, int64_t *out) {
    const char *text = lex_arg(command, key);
    if (text == NULL) {
        if (required) {
            return ST_BAD_ARG;
        }
        *out = fallback;
        return ST_OK;
    }
    int64_t value = 0;
    StatusCode status = lex_parse_integer(text, &value);
    if (status != ST_OK) {
        return status;
    }
    if (value < low || value > high) {
        return ST_BAD_ARG;
    }
    *out = value;
    return ST_OK;
}

StatusCode lex_decode_choice(const CommandLine *command, const char *key,
                             const char *const choices[], size_t choice_count,
                             bool required, const char *fallback,
                             const char **out) {
    const char *text = lex_arg(command, key);
    if (text == NULL) {
        if (required) {
            return ST_BAD_ARG;
        }
        *out = fallback;
        return ST_OK;
    }
    for (size_t i = 0; i < choice_count; ++i) {
        if (strcmp(text, choices[i]) == 0) {
            *out = text;
            return ST_OK;
        }
    }
    return ST_BAD_ARG;
}

StatusCode lex_decode_ident(const CommandLine *command, const char *key,
                            bool required, const char *fallback,
                            const char **out) {
    const char *text = lex_arg(command, key);
    if (text == NULL) {
        if (required) {
            return ST_BAD_ARG;
        }
        *out = fallback;
        return ST_OK;
    }
    size_t length = strlen(text);
    if (length < 1 || length > TB_MAX_ID) {
        return ST_BAD_ARG;
    }
    for (size_t i = 0; i < length; ++i) {
        char ch = text[i];
        if (!(lex_alpha(ch) || lex_digit(ch) || ch == '_' || ch == '-')) {
            return ST_BAD_ARG;
        }
    }
    *out = text;
    return ST_OK;
}

StatusCode lex_ensure_keys(const CommandLine *command,
                           const char *const allowed[], size_t allowed_count) {
    for (int index = 0; index < command->argc; ++index) {
        bool found = false;
        for (size_t allowed_index = 0; allowed_index < allowed_count; ++allowed_index) {
            if (strcmp(command->args[index].key, allowed[allowed_index]) == 0) {
                found = true;
                break;
            }
        }
        if (!found) {
            return ST_SYNTAX;
        }
    }
    return ST_OK;
}
