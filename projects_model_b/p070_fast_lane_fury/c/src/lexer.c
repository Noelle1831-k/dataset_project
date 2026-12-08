#include "common.h"

static bool ascii_word(const char *text) {
    if (text == NULL || *text == '\0') {
        return false;
    }
    for (const char *cursor = text; *cursor != '\0'; ++cursor) {
        if (!((*cursor >= 'a' && *cursor <= 'z') || (*cursor >= 'A' && *cursor <= 'Z'))) {
            return false;
        }
    }
    return true;
}

static bool ascii_key(const char *text) {
    if (text == NULL || *text < 'a' || *text > 'z') {
        return false;
    }
    for (const char *cursor = text; *cursor != '\0'; ++cursor) {
        bool lower = *cursor >= 'a' && *cursor <= 'z';
        bool digit = *cursor >= '0' && *cursor <= '9';
        if (!lower && !digit && *cursor != '_') {
            return false;
        }
    }
    return true;
}

static void copy_upper(char *out, size_t capacity, const char *text) {
    size_t index = 0;
    while (text[index] != '\0' && index + 1 < capacity) {
        char ch = text[index];
        out[index] = (char)(ch >= 'a' && ch <= 'z' ? ch - 'a' + 'A' : ch);
        ++index;
    }
    out[index] = '\0';
}

StatusCode lex_parse(const char *line, Command *command) {
    char buffer[FURY_LINE_CAP];
    command->count = 0;
    command->name[0] = '\0';
    command->status = ST_OK;
    size_t length = strlen(line);
    if (length >= sizeof(buffer)) {
        command->status = ST_SYNTAX;
        return command->status;
    }
    memcpy(buffer, line, length + 1);
    char *token = strtok(buffer, " \t\r\n");
    if (token == NULL) {
        command->status = ST_EMPTY;
        return command->status;
    }
    if (!ascii_word(token) || strlen(token) >= FURY_NAME_CAP) {
        command->status = ST_SYNTAX;
        return command->status;
    }
    copy_upper(command->name, FURY_NAME_CAP, token);
    while ((token = strtok(NULL, " \t\r\n")) != NULL) {
        char *equals = strchr(token, '=');
        if (equals == NULL || strchr(equals + 1, '=') != NULL) {
            command->status = ST_SYNTAX;
            return command->status;
        }
        *equals = '\0';
        char *key = token;
        char *value = equals + 1;
        if (!ascii_key(key) || value[0] == '\0' || command->count >= FURY_PARAM_CAP ||
            strlen(key) >= FURY_KEY_CAP || strlen(value) >= FURY_VALUE_CAP) {
            command->status = ST_SYNTAX;
            return command->status;
        }
        for (int index = 0; index < command->count; ++index) {
            if (strcmp(command->keys[index], key) == 0) {
                command->status = ST_SYNTAX;
                return command->status;
            }
        }
        snprintf(command->keys[command->count], FURY_KEY_CAP, "%s", key);
        snprintf(command->values[command->count], FURY_VALUE_CAP, "%s", value);
        command->count += 1;
    }
    return command->status;
}

const char *lex_get(const Command *command, const char *key) {
    for (int index = 0; index < command->count; ++index) {
        if (strcmp(command->keys[index], key) == 0) {
            return command->values[index];
        }
    }
    return NULL;
}

bool lex_has_keys(const Command *command, const char *const *required, int required_count,
                  const char *const *optional, int optional_count) {
    if (command->status != ST_OK) {
        return false;
    }
    for (int index = 0; index < command->count; ++index) {
        bool allowed = false;
        for (int req = 0; req < required_count; ++req) {
            allowed = allowed || strcmp(command->keys[index], required[req]) == 0;
        }
        for (int opt = 0; opt < optional_count; ++opt) {
            allowed = allowed || strcmp(command->keys[index], optional[opt]) == 0;
        }
        if (!allowed) {
            return false;
        }
    }
    for (int req = 0; req < required_count; ++req) {
        if (lex_get(command, required[req]) == NULL) {
            return false;
        }
    }
    return true;
}

bool lex_parse_int(const char *text, int64_t *value) {
    if (text == NULL || text[0] == '\0') {
        return false;
    }
    int64_t parsed = 0;
    for (const char *cursor = text; *cursor != '\0'; ++cursor) {
        if (*cursor < '0' || *cursor > '9') {
            return false;
        }
        parsed = parsed * 10 + (*cursor - '0');
        if (parsed > 1000000000LL) {
            return false;
        }
    }
    *value = parsed;
    return true;
}

const char *lex_error_text(StatusCode status) {
    switch (status) {
        case ST_BAD_ARG: return "BAD_ARG";
        case ST_NOT_FOUND: return "NOT_FOUND";
        case ST_EMPTY: return "EMPTY";
        case ST_SYNTAX: return "SYNTAX";
        case ST_DUPLICATE: return "DUP_ID";
        case ST_NO_HISTORY: return "NO_HISTORY";
        case ST_UNKNOWN: return "UNKNOWN";
        default: return "UNKNOWN";
    }
}
