#include "common.h"

static bool ascii_alpha(char ch) {
    return (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z');
}

static bool ascii_digit(char ch) {
    return ch >= '0' && ch <= '9';
}

static bool ascii_lower(char ch) {
    return ch >= 'a' && ch <= 'z';
}

static bool ascii_upper(char ch) {
    return ch >= 'A' && ch <= 'Z';
}

static bool valid_value(const char *text) {
    size_t length = strlen(text);
    if (length == 0 || length > 32) {
        return false;
    }
    for (size_t index = 0; index < length; ++index) {
        char ch = text[index];
        if (!(ascii_alpha(ch) || ascii_digit(ch) || ch == '_' || ch == '-' ||
              ch == '/' || ch == '.')) {
            return false;
        }
    }
    return true;
}

static bool has_key(const Command *command, const char *key) {
    for (int index = 0; index < command->argc; ++index) {
        if (strcmp(command->args[index].key, key) == 0) {
            return true;
        }
    }
    return false;
}

static void copy_text(char *target, size_t cap, const char *source) {
    if (cap == 0) {
        return;
    }
    snprintf(target, cap, "%s", source);
}

const char *lex_status_name(StatusCode status) {
    switch (status) {
        case ST_OK: return "OK";
        case ST_SYNTAX: return "SYNTAX";
        case ST_BAD_ARG: return "ARG";
        case ST_RANGE: return "RANGE";
        case ST_EXISTS: return "EXISTS";
        case ST_NOT_FOUND: return "NOT_FOUND";
        case ST_EMPTY: return "EMPTY";
        case ST_UNKNOWN: return "UNKNOWN";
    }
    return "UNKNOWN";
}

void lex_format_error(StatusCode status, const char *detail, char *out, size_t cap) {
    if (cap == 0) {
        return;
    }
    if (detail != NULL && detail[0] != '\0') {
        snprintf(out, cap, "ERR %s %s", lex_status_name(status), detail);
    } else {
        snprintf(out, cap, "ERR %s", lex_status_name(status));
    }
}

StatusCode lex_tokenize(const char *line, Command *command) {
    memset(command, 0, sizeof(*command));
    char work[4096];
    copy_text(work, sizeof(work), line);
    char *start = work;
    while (*start != '\0' && isspace((unsigned char)*start)) {
        ++start;
    }
    if (*start == '\0') {
        return ST_OK;
    }
    char *end = start + strlen(start);
    while (end > start && isspace((unsigned char)end[-1])) {
        --end;
    }
    *end = '\0';
    char words[9][80];
    int count = 0;
    char *cursor = start;
    while (*cursor != '\0') {
        while (*cursor != '\0' && isspace((unsigned char)*cursor)) {
            ++cursor;
        }
        if (*cursor == '\0') {
            break;
        }
        char *token = cursor;
        while (*cursor != '\0' && !isspace((unsigned char)*cursor)) {
            ++cursor;
        }
        size_t length = (size_t)(cursor - token);
        if (*cursor != '\0') {
            *cursor = '\0';
            ++cursor;
        }
        if (count >= 9 || length >= sizeof(words[0])) {
            command->status = ST_SYNTAX;
            return ST_SYNTAX;
        }
        memcpy(words[count], token, length + 1);
        ++count;
    }
    if (count == 0 || strlen(words[0]) > 16) {
        command->status = ST_SYNTAX;
        return ST_SYNTAX;
    }
    for (size_t index = 0; words[0][index] != '\0'; ++index) {
        if (!ascii_upper(words[0][index])) {
            command->status = ST_SYNTAX;
            return ST_SYNTAX;
        }
    }
    copy_text(command->name, sizeof(command->name), words[0]);
    for (int index = 1; index < count; ++index) {
        char *part = words[index];
        char *equals = strchr(part, '=');
        if (equals == NULL || equals == part || equals[1] == '\0') {
            command->status = ST_SYNTAX;
            return ST_SYNTAX;
        }
        *equals = '\0';
        const char *key = part;
        const char *value = equals + 1;
        size_t key_length = strlen(key);
        if (key_length == 0 || key_length > 16 || !valid_value(value)) {
            command->status = ST_SYNTAX;
            return ST_SYNTAX;
        }
        for (size_t pos = 0; pos < key_length; ++pos) {
            if (!ascii_lower(key[pos])) {
                command->status = ST_SYNTAX;
                return ST_SYNTAX;
            }
        }
        if (has_key(command, key)) {
            command->status = ST_SYNTAX;
            return ST_SYNTAX;
        }
        copy_text(command->args[command->argc].key, sizeof(command->args[0].key), key);
        copy_text(command->args[command->argc].value, sizeof(command->args[0].value), value);
        ++command->argc;
    }
    return ST_OK;
}

const char *lex_arg(const Command *command, const char *key) {
    for (int index = 0; index < command->argc; ++index) {
        if (strcmp(command->args[index].key, key) == 0) {
            return command->args[index].value;
        }
    }
    return NULL;
}

StatusCode lex_exact(const Command *command, const char *const names[], int name_count,
                     char *detail, size_t cap) {
    for (int index = 0; index < name_count; ++index) {
        if (!has_key(command, names[index])) {
            copy_text(detail, cap, names[index]);
            return ST_BAD_ARG;
        }
    }
    for (int index = 0; index < command->argc; ++index) {
        bool found = false;
        for (int name_index = 0; name_index < name_count; ++name_index) {
            if (strcmp(command->args[index].key, names[name_index]) == 0) {
                found = true;
                break;
            }
        }
        if (!found) {
            copy_text(detail, cap, command->args[index].key);
            return ST_BAD_ARG;
        }
    }
    return ST_OK;
}

StatusCode lex_decode_int(const char *text, int64_t *value) {
    if (text == NULL || text[0] == '\0') {
        return ST_BAD_ARG;
    }
    int sign = 1;
    size_t index = 0;
    if (text[0] == '-') {
        sign = -1;
        index = 1;
    }
    if (text[index] == '\0') {
        return ST_BAD_ARG;
    }
    int64_t result = 0;
    for (; text[index] != '\0'; ++index) {
        if (!ascii_digit(text[index])) {
            return ST_BAD_ARG;
        }
        result = result * 10 + (text[index] - '0');
        if (result > 2147483647LL) {
            return ST_BAD_ARG;
        }
    }
    *value = result * sign;
    return ST_OK;
}

StatusCode lex_validate_team(const char *name) {
    return (name == NULL || name[0] == '\0' || strlen(name) > 15) ? ST_BAD_ARG : ST_OK;
}

StatusCode lex_validate_league(const char *league) {
    return (league == NULL || league[0] == '\0' || strlen(league) > 12) ? ST_BAD_ARG : ST_OK;
}
