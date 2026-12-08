#include "common.h"

const char *status_text(StatusCode code) {
    switch (code) {
        case ST_OK: return "OK";
        case ST_BAD_ARG: return "ARG";
        case ST_SYNTAX: return "SYNTAX";
        case ST_DUP: return "DUP";
        case ST_RANGE: return "RANGE";
        case ST_ROLE: return "ROLE";
        case ST_WEAPON: return "WEAPON";
        case ST_NOT_FOUND: return "NOT_FOUND";
        case ST_SELF: return "SELF";
        case ST_AMMO: return "AMMO";
        case ST_DOWN: return "DOWN";
        case ST_HISTORY: return "HISTORY";
        case ST_METRIC: return "METRIC";
        case ST_CMD: return "CMD";
        case ST_NOMEM: return "NOMEM";
        default: return "INTERNAL";
    }
}

static bool lex_is_space(char ch) {
    return ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n';
}

StatusCode lex_command(const char *line, Parsed *parsed) {
    char tokens[TOKEN_MAX][TOKEN_LEN];
    int count = 0;
    const char *cursor = line;
    memset(parsed, 0, sizeof(*parsed));
    while (*cursor != '\0') {
        while (lex_is_space(*cursor)) {
            ++cursor;
        }
        if (*cursor == '\0') {
            break;
        }
        if (count >= TOKEN_MAX) {
            return ST_SYNTAX;
        }
        size_t used = 0;
        while (*cursor != '\0' && !lex_is_space(*cursor)) {
            if (used + 1 >= TOKEN_LEN) {
                return ST_SYNTAX;
            }
            tokens[count][used++] = *cursor++;
        }
        tokens[count][used] = '\0';
        ++count;
    }
    if (count == 0 || tokens[0][0] == '#') {
        return ST_OK;
    }
    parsed->actionable = true;
    size_t command_len = strlen(tokens[0]);
    if (command_len >= sizeof(parsed->command)) {
        return ST_SYNTAX;
    }
    for (size_t index = 0; index <= command_len; ++index) {
        parsed->command[index] = (char)toupper((unsigned char)tokens[0][index]);
    }
    for (int index = 1; index < count; ++index) {
        char *equals = strchr(tokens[index], '=');
        if (equals == NULL || strchr(equals + 1, '=') != NULL
            || equals == tokens[index] || equals[1] == '\0') {
            return ST_SYNTAX;
        }
        if (parsed->argc >= CLI_ARG_MAX) {
            return ST_SYNTAX;
        }
        *equals = '\0';
        KeyValue *slot = &parsed->args[parsed->argc];
        if (strlen(tokens[index]) >= sizeof(slot->key)
            || strlen(equals + 1) >= sizeof(slot->value)) {
            return ST_SYNTAX;
        }
        strcpy(slot->key, tokens[index]);
        strcpy(slot->value, equals + 1);
        for (int prior = 0; prior < parsed->argc; ++prior) {
            if (strcmp(parsed->args[prior].key, slot->key) == 0) {
                return ST_SYNTAX;
            }
        }
        ++parsed->argc;
    }
    return ST_OK;
}

int lex_key_index(const Parsed *parsed, const char *key) {
    for (int index = 0; index < parsed->argc; ++index) {
        if (strcmp(parsed->args[index].key, key) == 0) {
            return index;
        }
    }
    return -1;
}

StatusCode lex_parse_i64(const char *text, int64_t low, int64_t high, int64_t *out) {
    const char *cursor = text;
    bool negative = false;
    if (*cursor == '-') {
        negative = true;
        ++cursor;
    }
    if (*cursor == '\0') {
        return ST_BAD_ARG;
    }
    int64_t value = 0;
    while (*cursor != '\0') {
        if (*cursor < '0' || *cursor > '9') {
            return ST_BAD_ARG;
        }
        int digit = *cursor - '0';
        if (value > (INT64_MAX - digit) / 10) {
            return ST_RANGE;
        }
        value = value * 10 + digit;
        ++cursor;
    }
    if (negative) {
        value = -value;
    }
    if (value < low || value > high) {
        return ST_RANGE;
    }
    *out = value;
    return ST_OK;
}

StatusCode lex_require(const Parsed *parsed, const char *const *required,
                       size_t required_count, const char *const *optional,
                       size_t optional_count) {
    for (size_t index = 0; index < required_count; ++index) {
        if (lex_key_index(parsed, required[index]) < 0) {
            return ST_BAD_ARG;
        }
    }
    for (int index = 0; index < parsed->argc; ++index) {
        bool allowed = false;
        for (size_t check = 0; check < required_count; ++check) {
            if (strcmp(parsed->args[index].key, required[check]) == 0) {
                allowed = true;
            }
        }
        for (size_t check = 0; check < optional_count; ++check) {
            if (strcmp(parsed->args[index].key, optional[check]) == 0) {
                allowed = true;
            }
        }
        if (!allowed) {
            return ST_BAD_ARG;
        }
    }
    return ST_OK;
}
