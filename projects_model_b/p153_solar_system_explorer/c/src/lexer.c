#include "common.h"

const char *st_code(StatusCode status) {
    switch (status) {
        case ST_BAD_ARG: return "ERR ARG";
        case ST_NOT_FOUND: return "ERR NOT_FOUND";
        case ST_EXISTS: return "ERR EXISTS";
        case ST_CONSTRAINT: return "ERR CONSTRAINT";
        case ST_RANGE: return "ERR RANGE";
        case ST_DUPLICATE: return "ERR DUPLICATE";
        case ST_SYNTAX: return "ERR SYNTAX";
        default: return "";
    }
}

static bool lex_command_ok(const char *text) {
    if (text[0] < 'A' || text[0] > 'Z') {
        return false;
    }
    for (const char *p = text; *p != '\0'; ++p) {
        if (!((*p >= 'A' && *p <= 'Z') || (*p >= '0' && *p <= '9') || *p == '_')) {
            return false;
        }
    }
    return true;
}

static bool lex_key_ok(const char *text) {
    if (text[0] < 'a' || text[0] > 'z') {
        return false;
    }
    for (const char *p = text; *p != '\0'; ++p) {
        if (!((*p >= 'a' && *p <= 'z') || (*p >= '0' && *p <= '9') || *p == '_')) {
            return false;
        }
    }
    return true;
}

void lex_init_line(ParsedLine *line) {
    line->command[0] = '\0';
    line->args.count = 0;
}

StatusCode lex_parse_line(const char *raw, ParsedLine *line) {
    char copy[MAX_LINE + 1];
    size_t length = strlen(raw);
    if (length > MAX_LINE) {
        return ST_BAD_ARG;
    }
    memcpy(copy, raw, length + 1);
    char *start = copy;
    while (*start == ' ' || *start == '\t' || *start == '\r' || *start == '\n') {
        ++start;
    }
    char *finish = copy + length;
    while (finish > start && (finish[-1] == ' ' || finish[-1] == '\t'
                              || finish[-1] == '\r' || finish[-1] == '\n')) {
        --finish;
    }
    *finish = '\0';
    lex_init_line(line);
    if (*start == '\0') {
        return ST_OK;
    }
    char *cursor = start;
    char *end = cursor;
    while (*end != '\0' && *end != ' ' && *end != '\t') {
        ++end;
    }
    size_t command_len = (size_t)(end - cursor);
    if (command_len == 0 || command_len >= MAX_CMD) {
        return ST_SYNTAX;
    }
    memcpy(line->command, cursor, command_len);
    line->command[command_len] = '\0';
    if (!lex_command_ok(line->command)) {
        return ST_SYNTAX;
    }
    cursor = end;
    while (*cursor != '\0') {
        while (*cursor == ' ' || *cursor == '\t') {
            ++cursor;
        }
        if (*cursor == '\0') {
            break;
        }
        char *token = cursor;
        while (*cursor != '\0' && *cursor != ' ' && *cursor != '\t') {
            ++cursor;
        }
        if (*cursor != '\0') {
            *cursor = '\0';
            ++cursor;
        }
        char *equal = strchr(token, '=');
        if (equal == NULL || equal == token || equal[1] == '\0'
            || strlen(token) >= MAX_KEY + MAX_VALUE) {
            return ST_SYNTAX;
        }
        *equal = '\0';
        const char *key = token;
        const char *value = equal + 1;
        if (!lex_key_ok(key) || strlen(value) >= MAX_VALUE) {
            return ST_SYNTAX;
        }
        for (int i = 0; i < line->args.count; ++i) {
            if (strcmp(line->args.keys[i], key) == 0) {
                return ST_DUPLICATE;
            }
        }
        if (line->args.count >= MAX_ARGS) {
            return ST_BAD_ARG;
        }
        int slot = line->args.count++;
        snprintf(line->args.keys[slot], MAX_KEY, "%s", key);
        snprintf(line->args.values[slot], MAX_VALUE, "%s", value);
    }
    return ST_OK;
}

StatusCode lex_parse_i64(const char *text, int64_t low, int64_t high, int64_t *out) {
    if (text == NULL || *text == '\0') {
        return ST_BAD_ARG;
    }
    int64_t value = 0;
    for (const char *p = text; *p != '\0'; ++p) {
        if (*p < '0' || *p > '9') {
            return ST_BAD_ARG;
        }
        int digit = *p - '0';
        if (value > (high - digit) / 10) {
            return ST_BAD_ARG;
        }
        value = value * 10 + digit;
    }
    if (value < low || value > high) {
        return ST_BAD_ARG;
    }
    *out = value;
    return ST_OK;
}

StatusCode lex_require(const Args *args, const char *key, const char **out) {
    for (int i = 0; i < args->count; ++i) {
        if (strcmp(args->keys[i], key) == 0) {
            *out = args->values[i];
            return ST_OK;
        }
    }
    return ST_BAD_ARG;
}

const char *lex_opt(const Args *args, const char *key) {
    const char *value = NULL;
    if (lex_require(args, key, &value) != ST_OK) {
        return NULL;
    }
    return value;
}

StatusCode lex_reject_unknown(const Args *args, const char *const *allowed, int count) {
    for (int i = 0; i < args->count; ++i) {
        bool known = false;
        for (int j = 0; j < count; ++j) {
            if (strcmp(args->keys[i], allowed[j]) == 0) {
                known = true;
                break;
            }
        }
        if (!known) {
            return ST_BAD_ARG;
        }
    }
    return ST_OK;
}
