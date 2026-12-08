#include "common.h"

typedef struct {
    const char *name;
    int arity;
} ArityRow;

static const ArityRow kArity[] = {
    {"INIT", 3},       {"REGISTER", 5}, {"RUN", 6},        {"TUNE", 4},
    {"INSPECT", 2},    {"FILTER", 3},   {"LEADERBOARD", 2}, {"STATS", 1},
    {"ROLLBACK", 2},   {"EXIT", 1},     {"QUIT", 1},
};

int lex_split(char *line, char **tokens, int max_tokens)
{
    int count = 0;
    char *p = line;
    while (*p != '\0') {
        while (*p != '\0' && isspace((unsigned char)*p)) {
            p++;
        }
        if (*p == '\0') {
            break;
        }
        if (count >= max_tokens) {
            return max_tokens + 1;
        }
        tokens[count] = p;
        count++;
        while (*p != '\0' && !isspace((unsigned char)*p)) {
            p++;
        }
        if (*p != '\0') {
            *p = '\0';
            p++;
        }
    }
    return count;
}

StatusCode lex_check_arity(const char *head, int count)
{
    size_t index = 0;
    if (count > TOKEN_LIMIT) {
        return ST_SYNTAX;
    }
    for (index = 0; index < sizeof(kArity) / sizeof(kArity[0]); index++) {
        if (strcmp(kArity[index].name, head) == 0) {
            if (kArity[index].arity != count) {
                return ST_SYNTAX;
            }
            return ST_OK;
        }
    }
    return ST_OK;
}

bool lex_valid_id(const char *token)
{
    size_t index = 0;
    size_t length = strlen(token);
    if (length == 0 || length > 8) {
        return false;
    }
    if (token[0] < 'A' || token[0] > 'Z') {
        return false;
    }
    for (index = 1; index < length; index++) {
        char ch = token[index];
        bool alpha = ch >= 'A' && ch <= 'Z';
        bool digit = ch >= '0' && ch <= '9';
        if (!alpha && !digit && ch != '_') {
            return false;
        }
    }
    return true;
}

StatusCode lex_parse_int(const char *token, int64_t lo, int64_t hi, int64_t *out)
{
    size_t start = 0;
    size_t length = 0;
    size_t index = 0;
    bool negative = false;
    uint64_t magnitude = 0;
    if (token[0] == '-') {
        negative = true;
        start = 1;
    } else if (token[0] == '+') {
        return ST_BAD_ARG;
    }
    length = strlen(token) - start;
    if (length == 0 || length > 19) {
        return ST_BAD_ARG;
    }
    for (index = start; token[index] != '\0'; index++) {
        char ch = token[index];
        if (ch < '0' || ch > '9') {
            return ST_BAD_ARG;
        }
        magnitude = magnitude * 10ULL + (uint64_t)(ch - '0');
    }
    if (magnitude > 1000000000000000000ULL) {
        return ST_BAD_ARG;
    }
    int64_t value = negative ? -(int64_t)magnitude : (int64_t)magnitude;
    if (value < lo || value > hi) {
        return ST_RANGE;
    }
    *out = value;
    return ST_OK;
}

StatusCode lex_parse_unsigned(const char *token, int64_t lo, int64_t hi, int64_t *out)
{
    if (token[0] == '-' || token[0] == '+') {
        return ST_BAD_ARG;
    }
    return lex_parse_int(token, lo, hi, out);
}

const char *lex_status_code(StatusCode status)
{
    switch (status) {
    case ST_OK:
        return "OK";
    case ST_SYNTAX:
        return "SYNTAX";
    case ST_BAD_ARG:
        return "ARG";
    case ST_RANGE:
        return "RANGE";
    case ST_DUP:
        return "DUP";
    case ST_NO_DRIVER:
        return "NO_DRIVER";
    case ST_NO_SESSION:
        return "NO_SESSION";
    case ST_LIMIT:
        return "LIMIT";
    case ST_EMPTY:
        return "NOTHING";
    case ST_OVERFLOW:
        return "OVERFLOW";
    }
    return "SYNTAX";
}
