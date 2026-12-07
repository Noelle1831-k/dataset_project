#include "common.h"

static bool lex_word_char(char ch) {
    return isalnum((unsigned char)ch) || ch == '_' || ch == '-';
}

static bool lex_same_lower(const char *left, const char *right) {
    size_t index = 0;
    while (left[index] != '\0' && right[index] != '\0') {
        if (tolower((unsigned char)left[index]) != tolower((unsigned char)right[index])) {
            return false;
        }
        index += 1;
    }
    return left[index] == '\0' && right[index] == '\0';
}

StatusCode lex_parse_line(const char *raw, ParsedLine *out) {
    char copy[SB_MAX_LINE + 1];
    char *token;
    out->blank = false;
    out->arg_count = 0;
    out->command[0] = '\0';
    if (strlen(raw) > SB_MAX_LINE) {
        return ST_SYNTAX;
    }
    snprintf(copy, sizeof(copy), "%s", raw);
    token = strtok(copy, " \t\r\n");
    if (token == NULL) {
        out->blank = true;
        return ST_OK;
    }
    if (strlen(token) >= SB_COMMAND_CAP) {
        return ST_SYNTAX;
    }
    for (size_t i = 0; token[i] != '\0'; ++i) {
        if (!isalpha((unsigned char)token[i])) {
            return ST_SYNTAX;
        }
        out->command[i] = (char)toupper((unsigned char)token[i]);
    }
    out->command[strlen(token)] = '\0';
    while ((token = strtok(NULL, " \t\r\n")) != NULL) {
        char *equal = strchr(token, '=');
        LexArg *arg;
        if (equal == NULL || equal == token || equal[1] == '\0' ||
            out->arg_count >= SB_MAX_ARGS) {
            return ST_SYNTAX;
        }
        if ((size_t)(equal - token) >= SB_KEY_CAP || strlen(equal + 1) >= SB_VALUE_CAP) {
            return ST_SYNTAX;
        }
        arg = &out->args[out->arg_count];
        for (size_t i = 0; i < (size_t)(equal - token); ++i) {
            if (!isalpha((unsigned char)token[i])) {
                return ST_SYNTAX;
            }
            arg->key[i] = (char)tolower((unsigned char)token[i]);
        }
        arg->key[equal - token] = '\0';
        snprintf(arg->value, sizeof(arg->value), "%s", equal + 1);
        for (int i = 0; i < out->arg_count; ++i) {
            if (strcmp(out->args[i].key, arg->key) == 0) {
                return ST_SYNTAX;
            }
        }
        out->arg_count += 1;
    }
    return ST_OK;
}

const char *lex_arg(const ParsedLine *line, const char *key) {
    for (int i = 0; i < line->arg_count; ++i) {
        if (strcmp(line->args[i].key, key) == 0) {
            return line->args[i].value;
        }
    }
    return NULL;
}

StatusCode lex_parse_int(const char *text, int64_t low, int64_t high, int64_t *out) {
    int64_t value = 0;
    const char *body = text;
    if (text == NULL || text[0] == '\0') {
        return ST_BAD_ARG;
    }
    if (body[0] == '+') {
        body += 1;
    }
    if (body[0] == '\0' || body[0] == '-') {
        return ST_BAD_ARG;
    }
    for (const char *cursor = body; *cursor != '\0'; ++cursor) {
        int digit;
        if (!isdigit((unsigned char)*cursor)) {
            return ST_BAD_ARG;
        }
        digit = *cursor - '0';
        if (value > (INT64_MAX - digit) / 10) {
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

StatusCode lex_decode_enum(const char *text, const char *const *allowed, int count,
                           char *out, size_t cap) {
    if (text == NULL) {
        return ST_BAD_ARG;
    }
    for (int i = 0; i < count; ++i) {
        if (lex_same_lower(text, allowed[i])) {
            snprintf(out, cap, "%s", allowed[i]);
            return ST_OK;
        }
    }
    return ST_BAD_ARG;
}

StatusCode lex_decode_word(const char *text, size_t maximum, char *out, size_t cap) {
    size_t length;
    if (text == NULL) {
        return ST_BAD_ARG;
    }
    length = strlen(text);
    if (length < 1 || length > maximum || length >= cap) {
        return ST_BAD_ARG;
    }
    for (size_t i = 0; i < length; ++i) {
        if (!lex_word_char(text[i])) {
            return ST_BAD_ARG;
        }
    }
    snprintf(out, cap, "%s", text);
    return ST_OK;
}

StatusCode lex_require_keys(const ParsedLine *line, const char *const *required,
                            int required_count, const char *const *optional,
                            int optional_count) {
    for (int i = 0; i < line->arg_count; ++i) {
        bool allowed = false;
        for (int j = 0; j < required_count && !allowed; ++j) {
            allowed = strcmp(line->args[i].key, required[j]) == 0;
        }
        for (int j = 0; j < optional_count && !allowed; ++j) {
            allowed = strcmp(line->args[i].key, optional[j]) == 0;
        }
        if (!allowed) {
            return ST_SYNTAX;
        }
    }
    for (int i = 0; i < required_count; ++i) {
        if (lex_arg(line, required[i]) == NULL) {
            return ST_BAD_ARG;
        }
    }
    return ST_OK;
}

const char *lex_status_name(StatusCode status) {
    switch (status) {
        case ST_OK: return "OK";
        case ST_BAD_ARG: return "BAD_ARG";
        case ST_NOT_FOUND: return "NOTFOUND";
        case ST_EMPTY: return "EMPTY";
        case ST_SYNTAX: return "SYNTAX";
        case ST_EXISTS: return "EXISTS";
        case ST_STATE: return "STATE";
        case ST_CAPACITY: return "CAPACITY";
        case ST_RANGE: return "RANGE";
        default: return "UNKNOWN";
    }
}
