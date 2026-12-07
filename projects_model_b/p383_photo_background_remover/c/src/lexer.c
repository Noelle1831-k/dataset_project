/* Strict tokenization and numeric decoders for the photo CLI. */

#include "common.h"

int lex_tokenize(char *line, char **tokens, int *count)
{
    int used = 0;
    char *token = strtok(line, " \t\r\n\v\f");
    while (token != NULL) {
        if (used >= LEX_MAX_TOKENS) {
            return -1;
        }
        tokens[used] = token;
        used += 1;
        token = strtok(NULL, " \t\r\n\v\f");
    }
    *count = used;
    return 0;
}

bool lex_parse_int(const char *text, int64_t *value)
{
    int start = 0;
    bool negative = false;
    int digits = 0;
    int64_t magnitude = 0;
    if (text == NULL || text[0] == '\0') {
        return false;
    }
    if (text[0] == '-') {
        negative = true;
        start = 1;
    }
    if (text[start] == '\0') {
        return false;
    }
    for (int i = start; text[i] != '\0'; ++i) {
        if (text[i] < '0' || text[i] > '9') {
            return false;
        }
        magnitude = magnitude * 10 + (text[i] - '0');
        digits += 1;
        if (digits > 9) {
            return false;
        }
    }
    *value = negative ? -magnitude : magnitude;
    return true;
}

bool lex_id_valid(const char *text)
{
    size_t length = 0;
    if (text == NULL || text[0] == '\0') {
        return false;
    }
    for (const char *p = text; *p != '\0'; ++p) {
        length += 1;
        if (length > ID_MAX) {
            return false;
        }
        if (!isalnum((unsigned char)*p) && *p != '_' && *p != '-') {
            return false;
        }
    }
    return true;
}

bool lex_parse_range(const char *text, int64_t low, int64_t high, int64_t *value)
{
    int64_t parsed = 0;
    if (!lex_parse_int(text, &parsed)) {
        return false;
    }
    if (parsed < low || parsed > high) {
        return false;
    }
    *value = parsed;
    return true;
}
