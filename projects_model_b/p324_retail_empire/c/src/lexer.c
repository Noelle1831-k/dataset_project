#include "common.h"

void lex_upper(char *text) {
    for (size_t i = 0; text[i] != '\0'; ++i) {
        text[i] = (char)toupper((unsigned char)text[i]);
    }
}

StatusCode lex_parse_line(const char *line, Parsed *out) {
    char buffer[256];
    memset(out, 0, sizeof(*out));
    if (strlen(line) >= sizeof(buffer)) return ST_SYNTAX;
    strcpy(buffer, line);
    char *token = strtok(buffer, " \t\r\n");
    int count = 0;
    while (token != NULL) {
        if (count > MAX_ARGS) return ST_SYNTAX;
        if (count == 0) {
            if (strlen(token) > 15) return ST_SYNTAX;
            strcpy(out->cmd, token);
            lex_upper(out->cmd);
        } else {
            if (strlen(token) > 24) return ST_SYNTAX;
            if (strlen(token) > 31) return ST_SYNTAX;
            strcpy(out->args[count - 1], token);
        }
        count += 1;
        token = strtok(NULL, " \t\r\n");
    }
    if (count == 0) return ST_SYNTAX;
    out->argc = count - 1;
    return ST_OK;
}

bool lex_parse_i64(const char *text, int64_t low, int64_t high, int64_t *out) {
    size_t length = strlen(text);
    if (length == 0 || length > 18) return false;
    int64_t value = 0;
    for (size_t i = 0; i < length; ++i) {
        if (text[i] < '0' || text[i] > '9') return false;
        value = value * 10 + (text[i] - '0');
    }
    if (value < low || value > high) return false;
    *out = value;
    return true;
}

bool lex_valid_id(const char *text) {
    size_t length = strlen(text);
    if (length == 0 || length > 12) return false;
    for (size_t i = 0; i < length; ++i) {
        unsigned char ch = (unsigned char)text[i];
        bool alnum = isalnum(ch) != 0;
        if (!alnum && ch != '_' && ch != '-') return false;
    }
    return true;
}

bool lex_valid_sku(const char *text) {
    size_t length = strlen(text);
    if (length == 0 || length > 10) return false;
    for (size_t i = 0; i < length; ++i) {
        unsigned char ch = (unsigned char)text[i];
        bool alnum = isalnum(ch) != 0;
        if (!alnum && ch != '_' && ch != '-') return false;
    }
    return true;
}
