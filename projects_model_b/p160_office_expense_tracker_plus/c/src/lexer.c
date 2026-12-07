#include "common.h"

const char *lex_status_text(StatusCode status) {
    switch (status) {
    case ST_OK: return "OK";
    case ST_BAD_ARG: return "ARG";
    case ST_NOT_FOUND: return "NOT_FOUND";
    case ST_EMPTY: return "EMPTY";
    case ST_DUPLICATE: return "DUPLICATE";
    case ST_RANGE: return "RANGE";
    case ST_SYNTAX:
    default: return "SYNTAX";
    }
}

StatusCode lex_parse(const char *line, LexLine *out) {
    const char *cursor = line;
    int arg_index = 0;
    out->argc = 0;
    while (*cursor != '\0' && isspace((unsigned char)*cursor)) {
        ++cursor;
    }
    if (*cursor == '\0') {
        return ST_SYNTAX;
    }
    size_t command_len = 0;
    while (*cursor != '\0' && !isspace((unsigned char)*cursor)) {
        if (command_len + 1 >= LEX_MAX_COMMAND ||
            !isalpha((unsigned char)*cursor)) {
            return ST_SYNTAX;
        }
        out->command[command_len++] = (char)toupper((unsigned char)*cursor);
        ++cursor;
    }
    out->command[command_len] = '\0';
    if (command_len == 0) {
        return ST_SYNTAX;
    }
    while (*cursor != '\0') {
        while (*cursor != '\0' && isspace((unsigned char)*cursor)) {
            ++cursor;
        }
        if (*cursor == '\0') {
            break;
        }
        if (arg_index >= LEX_MAX_ARGS) {
            return ST_SYNTAX;
        }
        size_t token_len = 0;
        while (*cursor != '\0' && !isspace((unsigned char)*cursor)) {
            if (token_len + 1 >= LEX_TOKEN_CAP) {
                return ST_SYNTAX;
            }
            out->args[arg_index][token_len++] = *cursor++;
        }
        out->args[arg_index][token_len] = '\0';
        ++arg_index;
    }
    out->argc = arg_index;
    return ST_OK;
}

StatusCode lex_expect_arity(int argc, int low, int high) {
    return argc >= low && argc <= high ? ST_OK : ST_SYNTAX;
}

StatusCode lex_decode_id(const char *token, char out[DOM_TOKEN_CAP]) {
    size_t length = strlen(token);
    if (length == 0 || length >= DOM_TOKEN_CAP) {
        return ST_BAD_ARG;
    }
    for (size_t index = 0; index < length; ++index) {
        char ch = token[index];
        if (!isalnum((unsigned char)ch) && ch != '_' && ch != '-') {
            return ST_BAD_ARG;
        }
    }
    memcpy(out, token, length + 1);
    return ST_OK;
}

StatusCode lex_decode_scope(const char *token, char out[DOM_TOKEN_CAP]) {
    if (strcmp(token, "*") == 0) {
        memcpy(out, "*", 2);
        return ST_OK;
    }
    return lex_decode_id(token, out);
}

StatusCode lex_decode_amount(const char *token, int64_t *out) {
    size_t length = strlen(token);
    if (length == 0 || length > 10) {
        return ST_BAD_ARG;
    }
    int64_t value = 0;
    for (size_t index = 0; index < length; ++index) {
        if (!isdigit((unsigned char)token[index])) {
            return ST_BAD_ARG;
        }
        value = value * 10 + (token[index] - '0');
    }
    if (value > MAX_AMOUNT) {
        return ST_RANGE;
    }
    *out = value;
    return ST_OK;
}

StatusCode lex_decode_steps(const char *token, int *out) {
    int64_t value = 0;
    StatusCode status = lex_decode_amount(token, &value);
    if (status != ST_OK) {
        return status;
    }
    if (value > MAX_STEPS) {
        return ST_RANGE;
    }
    *out = (int)value;
    return ST_OK;
}

StatusCode lex_decode_top(const char *token, int *out) {
    return lex_decode_steps(token, out);
}
