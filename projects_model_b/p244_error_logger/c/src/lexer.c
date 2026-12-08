#include "common.h"

static bool lex_name_char(char ch) {
    return (ch >= 'A' && ch <= 'Z') || (ch >= '0' && ch <= '9') || ch == '_' || ch == '-';
}

static bool lex_message_char(char ch) {
    return lex_name_char(ch) || ch == '.' || ch == ':' || ch == '/';
}

static bool lex_known_command(const char *command) {
    static const char *const known[] = {
        "REGISTER", "UPDATE", "RESOLVE", "FILTER", "LEADERBOARD",
        "REPORT", "ROLLBACK", "INSPECT", "EXIT", "QUIT"
    };
    size_t index;
    for (index = 0; index < sizeof(known) / sizeof(known[0]); ++index) {
        if (strcmp(command, known[index]) == 0) {
            return true;
        }
    }
    return false;
}

const char *st_code(StatusCode status) {
    switch (status) {
        case ST_OK: return "OK";
        case ST_BAD_ARG: return "ARG";
        case ST_NOT_FOUND: return "NOT_FOUND";
        case ST_EMPTY: return "EMPTY";
        case ST_DUPLICATE: return "DUPLICATE";
        case ST_STATE: return "STATE";
        case ST_RANGE: return "RANGE";
        case ST_UNKNOWN: return "UNKNOWN";
        case ST_SYNTAX: return "SYNTAX";
        default: return "ARG";
    }
}

static int lex_arg_index(const Parsed *parsed, const char *key) {
    int index;
    for (index = 0; index < parsed->argc; ++index) {
        if (strcmp(parsed->keys[index], key) == 0) {
            return index;
        }
    }
    return -1;
}

StatusCode lex_validate(const Parsed *parsed, const char *const *allowed, int allowed_count,
                        const char *const *required, int required_count) {
    int index;
    int need;
    for (index = 0; index < parsed->argc; ++index) {
        int found = 0;
        int slot;
        for (slot = 0; slot < allowed_count; ++slot) {
            if (strcmp(parsed->keys[index], allowed[slot]) == 0) {
                found = 1;
                break;
            }
        }
        if (!found) {
            return ST_BAD_ARG;
        }
    }
    for (need = 0; need < required_count; ++need) {
        if (lex_arg_index(parsed, required[need]) < 0) {
            return ST_BAD_ARG;
        }
    }
    return ST_OK;
}

const char *lex_value(const Parsed *parsed, const char *key) {
    int index = lex_arg_index(parsed, key);
    return index < 0 ? NULL : parsed->values[index];
}

StatusCode lex_decode_name(const char *value, size_t limit, char *out, size_t cap) {
    size_t index;
    size_t length = strlen(value);
    if (length == 0 || length > limit || length + 1 > cap) {
        return ST_BAD_ARG;
    }
    for (index = 0; index < length; ++index) {
        char ch = (char)toupper((unsigned char)value[index]);
        if (!lex_name_char(ch)) {
            return ST_BAD_ARG;
        }
        out[index] = ch;
    }
    out[length] = '\0';
    return ST_OK;
}

StatusCode lex_decode_message(const char *value, char *out, size_t cap) {
    size_t index;
    size_t length = strlen(value);
    if (length == 0 || length > 40 || length + 1 > cap) {
        return ST_BAD_ARG;
    }
    for (index = 0; index < length; ++index) {
        char ch = (char)toupper((unsigned char)value[index]);
        if (!lex_message_char(ch)) {
            return ST_BAD_ARG;
        }
        out[index] = ch;
    }
    out[length] = '\0';
    return ST_OK;
}

StatusCode lex_decode_int(const char *value, int64_t minimum, int64_t maximum, int64_t *out) {
    size_t index;
    size_t length = strlen(value);
    int64_t number;
    if (length == 0 || length > 9) {
        return ST_BAD_ARG;
    }
    for (index = 0; index < length; ++index) {
        if (!isdigit((unsigned char)value[index])) {
            return ST_BAD_ARG;
        }
    }
    number = (int64_t)strtoll(value, NULL, 10);
    if (number < minimum || number > maximum) {
        return ST_RANGE;
    }
    *out = number;
    return ST_OK;
}

StatusCode lex_tokenize(const char *line, Parsed *out) {
    char copy[1024];
    char *token;
    int index = 0;
    memset(out, 0, sizeof(*out));
    if (strlen(line) + 1 > sizeof(copy)) {
        return ST_SYNTAX;
    }
    snprintf(copy, sizeof(copy), "%s", line);
    token = strtok(copy, " \t\r\n");
    if (token == NULL) {
        return ST_OK;
    }
    if (strlen(token) + 1 > sizeof(out->command)) {
        return ST_SYNTAX;
    }
    snprintf(out->command, sizeof(out->command), "%s", token);
    for (index = 0; out->command[index] != '\0'; ++index) {
        out->command[index] = (char)toupper((unsigned char)out->command[index]);
    }
    if (!lex_known_command(out->command)) {
        return ST_UNKNOWN;
    }
    while ((token = strtok(NULL, " \t\r\n")) != NULL) {
        const char *split;
        const char *second;
        int slot;
        size_t key_length;
        if (out->argc >= LOG_ARG_LIMIT) {
            return ST_SYNTAX;
        }
        split = strchr(token, '=');
        second = split == NULL ? NULL : strchr(split + 1, '=');
        if (split == NULL || second != NULL || split == token || split[1] == '\0') {
            return ST_SYNTAX;
        }
        key_length = (size_t)(split - token);
        if (key_length == 0 || key_length >= LOG_KEY_LEN ||
            strlen(split + 1) >= LOG_VALUE_LEN) {
            return ST_SYNTAX;
        }
        for (slot = 0; slot < out->argc; ++slot) {
            char key[LOG_KEY_LEN];
            size_t pos;
            for (pos = 0; pos < key_length; ++pos) {
                key[pos] = (char)tolower((unsigned char)token[pos]);
            }
            key[key_length] = '\0';
            if (strcmp(out->keys[slot], key) == 0) {
                return ST_SYNTAX;
            }
        }
        for (slot = 0; slot < (int)key_length; ++slot) {
            out->keys[out->argc][slot] = (char)tolower((unsigned char)token[slot]);
        }
        out->keys[out->argc][key_length] = '\0';
        snprintf(out->values[out->argc], LOG_VALUE_LEN, "%s", split + 1);
        out->argc += 1;
    }
    return ST_OK;
}
