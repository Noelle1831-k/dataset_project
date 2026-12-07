#include "common.h"

static int command_arity(const char *command)
{
    if (strcmp(command, "ADD") == 0) { return 5; }
    if (strcmp(command, "EDIT") == 0) { return 4; }
    if (strcmp(command, "DELETE") == 0) { return 1; }
    if (strcmp(command, "UNDO") == 0) { return 1; }
    if (strcmp(command, "FIND") == 0) { return 4; }
    if (strcmp(command, "SHOW") == 0) { return 1; }
    if (strcmp(command, "REPORT") == 0) { return 2; }
    return -1;
}

StatusCode lex_tokenize(const char *line, LexLine *out)
{
    size_t pos = 0;
    out->count = 0;
    while (line[pos] != '\0') {
        while (line[pos] != '\0' && isspace((unsigned char)line[pos])) {
            ++pos;
        }
        if (line[pos] == '\0') {
            break;
        }
        if (out->count >= MAX_TOKENS) {
            return ST_BAD_ARG;
        }
        size_t used = 0;
        while (line[pos] != '\0' && !isspace((unsigned char)line[pos])) {
            if (used >= MAX_TOKEN_LEN) {
                return ST_BAD_ARG;
            }
            out->token[out->count][used] = line[pos];
            ++used;
            ++pos;
        }
        out->token[out->count][used] = '\0';
        ++out->count;
    }
    return ST_OK;
}

bool lex_decode_int(const char *token, int64_t *value)
{
    size_t pos = 0;
    bool negative = false;
    if (token[0] == '+' || token[0] == '-') {
        negative = token[0] == '-';
        pos = 1;
    }
    if (token[pos] == '\0') {
        return false;
    }
    int64_t magnitude = 0;
    while (token[pos] != '\0') {
        char ch = token[pos];
        if (ch < '0' || ch > '9') {
            return false;
        }
        magnitude = magnitude * 10 + (ch - '0');
        if (magnitude > 2147483647LL) {
            return false;
        }
        ++pos;
    }
    *value = negative ? -magnitude : magnitude;
    return true;
}

bool lex_token_ok(const char *token, size_t limit)
{
    size_t length = strlen(token);
    if (length == 0 || length > limit) {
        return false;
    }
    for (size_t i = 0; i < length; ++i) {
        if (token[i] < 32 || token[i] > 126) {
            return false;
        }
    }
    return true;
}

bool lex_is_stop(const char *word)
{
    return strcmp(word, "EXIT") == 0 || strcmp(word, "QUIT") == 0;
}

StatusCode lex_validate(const LexLine *line, char command[16])
{
    if (line->count == 0) {
        return ST_BAD_ARG;
    }
    int arity = command_arity(line->token[0]);
    if (arity < 0) {
        return ST_BAD_ARG;
    }
    if (line->count - 1 != arity) {
        return ST_BAD_ARG;
    }
    strncpy(command, line->token[0], 15);
    command[15] = '\0';
    return ST_OK;
}
