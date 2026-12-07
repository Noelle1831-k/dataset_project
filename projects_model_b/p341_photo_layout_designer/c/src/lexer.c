#include "common.h"

static int lex_is_space(char ch) {
    return ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n' || ch == '\f' || ch == '\v';
}

int lex_split(char *line, Token *tok) {
    size_t len = strlen(line);
    size_t i = 0;
    size_t v = 0;
    tok->argc = 0;
    tok->verb[0] = '\0';
    while (i < len && lex_is_space(line[i])) {
        ++i;
    }
    if (i >= len) {
        return 0;
    }
    while (i < len && !lex_is_space(line[i])) {
        char ch = line[i];
        if (ch >= 'a' && ch <= 'z') {
            ch = (char)(ch - 32);
        }
        if (v + 1 < sizeof(tok->verb)) {
            tok->verb[v++] = ch;
        }
        ++i;
    }
    tok->verb[v] = '\0';
    while (i < len) {
        while (i < len && lex_is_space(line[i])) {
            ++i;
        }
        if (i >= len) {
            break;
        }
        if (tok->argc >= MAX_ARGS) {
            return tok->argc;
        }
        tok->args[tok->argc++] = &line[i];
        while (i < len && !lex_is_space(line[i])) {
            ++i;
        }
        if (i < len) {
            line[i] = '\0';
            ++i;
        }
    }
    return tok->argc;
}

LexCode lex_decode_int(const char *token, int64_t *out) {
    size_t start;
    size_t digits;
    int64_t value = 0;
    if (token == NULL || token[0] == '\0') {
        return LEX_ARGS;
    }
    start = token[0] == '-' ? 1 : 0;
    digits = strlen(token) - start;
    if (digits == 0 || digits > 9) {
        return LEX_ARGS;
    }
    for (size_t i = start; token[i] != '\0'; ++i) {
        if (token[i] < '0' || token[i] > '9') {
            return LEX_ARGS;
        }
    }
    for (size_t i = start; token[i] != '\0'; ++i) {
        value = value * 10 + (token[i] - '0');
    }
    *out = start == 1 ? -value : value;
    return LEX_OK;
}

LexCode lex_decode_id(const char *token, char *out) {
    size_t len;
    if (token == NULL || token[0] == '\0') {
        return LEX_ARGS;
    }
    len = strlen(token);
    if (len > ID_LIMIT) {
        return LEX_ARGS;
    }
    for (size_t i = 0; i < len; ++i) {
        char ch = token[i];
        bool ok = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z') ||
                  (ch >= '0' && ch <= '9') || ch == '_';
        if (!ok) {
            return LEX_ARGS;
        }
    }
    memcpy(out, token, len + 1);
    return LEX_OK;
}

LexCode lex_decode_uint(const char *token, int64_t low, int64_t high, int64_t *out) {
    int64_t value = 0;
    LexCode code = lex_decode_int(token, &value);
    if (code != LEX_OK) {
        return code;
    }
    if (value < low || value > high) {
        return LEX_RANGE;
    }
    *out = value;
    return LEX_OK;
}

LexCode lex_decode_operands(char **args, int argc, int id_count,
                            char (*ids)[ID_LIMIT + 1], int64_t *nums,
                            const Range *ranges, int range_count) {
    if (argc != id_count + range_count) {
        return LEX_ARGS;
    }
    for (int i = 0; i < id_count; ++i) {
        LexCode code = lex_decode_id(args[i], ids[i]);
        if (code != LEX_OK) {
            return code;
        }
    }
    for (int j = 0; j < range_count; ++j) {
        int64_t value = 0;
        LexCode code = lex_decode_uint(args[id_count + j], ranges[j].low, ranges[j].high, &value);
        if (code != LEX_OK) {
            return code;
        }
        nums[j] = value;
    }
    return LEX_OK;
}

const char *lex_code_name(LexCode code) {
    if (code == LEX_ARGS) {
        return "ARGS";
    }
    if (code == LEX_RANGE) {
        return "RANGE";
    }
    return "OK";
}
