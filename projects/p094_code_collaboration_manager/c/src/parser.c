#include "app.h"

static bool is_space_char(char ch)
{
    return ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n' ||
           ch == '\v' || ch == '\f';
}

int tokenize(char *line, char **tokens, int max_tokens)
{
    int count = 0;
    char *cursor = line;
    while (*cursor != '\0') {
        while (*cursor != '\0' && is_space_char(*cursor)) {
            cursor++;
        }
        if (*cursor == '\0') {
            break;
        }
        if (count >= max_tokens) {
            return count;
        }
        tokens[count] = cursor;
        count += 1;
        while (*cursor != '\0' && !is_space_char(*cursor)) {
            cursor++;
        }
        if (*cursor != '\0') {
            *cursor = '\0';
            cursor++;
        }
    }
    return count;
}

bool is_int_token(const char *tok)
{
    int idx;
    if (tok == NULL || tok[0] == '\0') {
        return false;
    }
    idx = tok[0] == '-' ? 1 : 0;
    if (tok[idx] == '\0') {
        return false;
    }
    while (tok[idx] != '\0') {
        if (tok[idx] < '0' || tok[idx] > '9') {
            return false;
        }
        idx += 1;
    }
    return true;
}

long long parse_ll(const char *tok)
{
    return strtoll(tok, NULL, 10);
}

bool in_range(const char *tok, long long low, long long high, long long *out)
{
    long long value;
    if (!is_int_token(tok)) {
        return false;
    }
    value = parse_ll(tok);
    if (value < low || value > high) {
        return false;
    }
    *out = value;
    return true;
}

bool valid_text(const char *tok, int limit, const char *allowed)
{
    int len;
    int idx;
    if (tok == NULL || tok[0] == '\0') {
        return false;
    }
    len = (int)strlen(tok);
    if (len > limit) {
        return false;
    }
    for (idx = 0; idx < len; idx++) {
        if (tok[idx] == '\0' || strchr(allowed, tok[idx]) == NULL) {
            return false;
        }
    }
    return true;
}

bool valid_id(const char *tok)
{
    return valid_text(tok, ID_LIMIT, ID_CHARS);
}

bool valid_path(const char *tok)
{
    return valid_text(tok, PATH_LIMIT, PATH_CHARS);
}
