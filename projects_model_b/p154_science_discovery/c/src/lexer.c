#include "common.h"

int lex_tokenize(char *line, char *tokens[], int max_tokens) {
    int count = 0;
    char *cursor = line;
    while (*cursor != '\0') {
        while (*cursor != '\0' && isspace((unsigned char)*cursor)) cursor += 1;
        if (*cursor == '\0') break;
        if (count >= max_tokens) return -1;
        tokens[count] = cursor;
        count += 1;
        while (*cursor != '\0' && !isspace((unsigned char)*cursor)) cursor += 1;
        if (*cursor != '\0') {
            *cursor = '\0';
            cursor += 1;
        }
    }
    return count;
}

bool lex_valid_id(const char *token) {
    size_t len = strlen(token);
    if (len == 0 || len > 24) return false;
    if (!isalpha((unsigned char)token[0]) || !isascii((unsigned char)token[0])) return false;
    for (size_t i = 1; i < len; ++i) {
        unsigned char ch = (unsigned char)token[i];
        if (!isascii(ch) || !(isalnum(ch) || ch == '_')) return false;
    }
    return true;
}

bool lex_parse_int(const char *token, int64_t low, int64_t high, int64_t *out) {
    size_t len = strlen(token);
    size_t start = token[0] == '-' ? 1 : 0;
    if (len == 0 || start == len || len - start > 12) return false;
    int64_t value = 0;
    for (size_t i = start; i < len; ++i) {
        if (token[i] < '0' || token[i] > '9') return false;
        value = value * 10 + (token[i] - '0');
    }
    if (start == 1) value = -value;
    if (value < low || value > high) return false;
    *out = value;
    return true;
}

bool lex_known_command(const char *command) {
    static const char *commands[] = {
        "REGISTER", "RUN", "UPDATE", "REMOVE", "FILTER", "ROLLBACK", "REPORT", "EXIT", "QUIT"
    };
    for (size_t i = 0; i < sizeof(commands) / sizeof(commands[0]); ++i) {
        if (strcmp(commands[i], command) == 0) return true;
    }
    return false;
}

const char *lex_error_name(StatusCode code) {
    switch (code) {
        case ST_BAD_ARG: return "ARGS";
        case ST_SYNTAX: return "SYNTAX";
        case ST_BAD_FIELD: return "FIELD";
        case ST_BAD_TIER: return "TIER";
        case ST_RANGE: return "RANGE";
        case ST_BAD_STATE: return "STATUS";
        case ST_DUP: return "DUP";
        case ST_NOT_FOUND: return "NOTFOUND";
        case ST_STATE: return "STATE";
        case ST_LIMIT: return "LIMIT";
        case ST_NOOP: return "NOOP";
        case ST_EMPTY: return "EMPTY";
        case ST_CMD: return "CMD";
        default: return "";
    }
}
