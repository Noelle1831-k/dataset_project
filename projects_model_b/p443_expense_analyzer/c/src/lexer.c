#include "common.h"

static bool lex_word_char(char ch)
{
    return ((ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z') ||
            (ch >= '0' && ch <= '9') || ch == '_');
}

const char *lex_err_name(ErrCode code)
{
    switch (code) {
    case EC_SYNTAX:
        return "SYNTAX";
    case EC_UNKNOWN_COMMAND:
        return "UNKNOWN_COMMAND";
    case EC_BAD_ARG:
        return "BAD_ARG";
    case EC_BAD_ID:
        return "BAD_ID";
    case EC_BAD_CATEGORY:
        return "BAD_CATEGORY";
    case EC_BAD_AMOUNT:
        return "BAD_AMOUNT";
    case EC_BAD_STEPS:
        return "BAD_STEPS";
    case EC_BAD_K:
        return "BAD_K";
    case EC_EXISTS:
        return "EXISTS";
    case EC_NOT_FOUND:
        return "NOT_FOUND";
    default:
        return "OK";
    }
}

ErrCode lex_tokenize(const char *line, TokenList *out)
{
    char copy[MAX_LINE_TEXT * 8];
    char *token;
    out->count = 0;
    if (strlen(line) >= sizeof(copy)) {
        return EC_SYNTAX;
    }
    strcpy(copy, line);
    token = strtok(copy, " \t\r\n");
    while (token != NULL) {
        if (out->count >= MAX_TOKENS || strlen(token) >= MAX_TOKEN) {
            return EC_SYNTAX;
        }
        strcpy(out->tokens[out->count], token);
        out->count++;
        token = strtok(NULL, " \t\r\n");
    }
    return EC_OK;
}

ErrCode lex_command(const TokenList *tokens, char out[16])
{
    int i;
    if (tokens->count == 0 || strlen(tokens->tokens[0]) > 15) {
        return EC_SYNTAX;
    }
    for (i = 0; tokens->tokens[0][i] != '\0'; i++) {
        char ch = tokens->tokens[0][i];
        if (!((ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z'))) {
            return EC_SYNTAX;
        }
        out[i] = (char)toupper((unsigned char)ch);
    }
    out[i] = '\0';
    return EC_OK;
}

ErrCode lex_word(const char *token, size_t maximum, ErrCode code,
                 char *out)
{
    size_t i;
    if (token == NULL || token[0] == '\0' || strlen(token) > maximum) {
        return code;
    }
    for (i = 0; token[i] != '\0'; i++) {
        if (!lex_word_char(token[i])) {
            return code;
        }
        out[i] = (char)tolower((unsigned char)token[i]);
    }
    out[i] = '\0';
    return EC_OK;
}

ErrCode lex_id(const char *token, char out[MAX_ID + 1])
{
    return lex_word(token, MAX_ID, EC_BAD_ID, out);
}

ErrCode lex_category(const char *token, char out[MAX_CAT + 1])
{
    return lex_word(token, MAX_CAT, EC_BAD_CATEGORY, out);
}

ErrCode lex_uint(const char *token, int64_t low, int64_t high, ErrCode code,
                 int64_t *out)
{
    int64_t value = 0;
    size_t i;
    if (token == NULL || token[0] == '\0' || strlen(token) > 10) {
        return code;
    }
    for (i = 0; token[i] != '\0'; i++) {
        if (token[i] < '0' || token[i] > '9') {
            return code;
        }
        value = value * 10 + (int64_t)(token[i] - '0');
    }
    if (value < low || value > high) {
        return code;
    }
    *out = value;
    return EC_OK;
}

ErrCode lex_amount(const char *token, int64_t *out)
{
    return lex_uint(token, 0, 1000000000LL, EC_BAD_AMOUNT, out);
}

ErrCode lex_steps(const char *token, int64_t *out)
{
    return lex_uint(token, 1, 1000, EC_BAD_STEPS, out);
}

ErrCode lex_k(const char *token, int64_t *out)
{
    return lex_uint(token, 1, 10000, EC_BAD_K, out);
}
