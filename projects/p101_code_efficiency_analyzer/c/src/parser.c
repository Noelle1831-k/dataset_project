#include "app.h"

#include <ctype.h>

static bool is_separator(char ch)
{
    return ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n' ||
           ch == '\v' || ch == '\f';
}

int tokenize(const char *line, Tokens *out)
{
    size_t pos = 0;
    out->count = 0;
    while (line[pos] != '\0') {
        while (line[pos] != '\0' && is_separator(line[pos])) {
            pos += 1;
        }
        if (line[pos] == '\0') {
            break;
        }
        size_t len = 0;
        while (line[pos] != '\0' && !is_separator(line[pos])) {
            if (out->count < MAX_TOKENS && len < MAX_TOKEN_LEN - 1) {
                out->tokens[out->count][len] = line[pos];
                len += 1;
            }
            pos += 1;
        }
        if (out->count < MAX_TOKENS) {
            out->tokens[out->count][len] = '\0';
            out->count += 1;
        }
    }
    return out->count;
}

bool parse_int(const char *token, int64_t *out)
{
    if (token == NULL || token[0] == '\0') {
        return false;
    }
    size_t pos = 0;
    int64_t sign = 1;
    if (token[0] == '-') {
        sign = -1;
        pos = 1;
    } else if (token[0] == '+') {
        pos = 1;
    }
    if (token[pos] == '\0') {
        return false;
    }
    int64_t value = 0;
    while (token[pos] != '\0') {
        char ch = token[pos];
        if (ch < '0' || ch > '9') {
            return false;
        }
        value = value * 10 + (int64_t)(ch - '0');
        if (value > INT_CEIL) {
            return false;
        }
        pos += 1;
    }
    *out = value == 0 ? 0 : sign * value;
    return true;
}

bool valid_id(const char *token)
{
    if (token == NULL) {
        return false;
    }
    size_t len = strlen(token);
    if (len < 1 || len > MAX_ID) {
        return false;
    }
    for (size_t i = 0; i < len; i += 1) {
        char ch = token[i];
        if ((ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z') ||
            (ch >= '0' && ch <= '9') || ch == '_' || ch == '-') {
            continue;
        }
        return false;
    }
    return true;
}

bool valid_name(const char *token)
{
    if (token == NULL) {
        return false;
    }
    size_t len = strlen(token);
    if (len < 1 || len > MAX_NAME) {
        return false;
    }
    for (size_t i = 0; i < len; i += 1) {
        unsigned char code = (unsigned char)token[i];
        if (code < 33 || code > 126) {
            return false;
        }
    }
    return true;
}

const char *field_of(const char *token)
{
    if (token == NULL) {
        return NULL;
    }
    if (strcmp(token, "n") == 0) {
        return "n";
    }
    if (strcmp(token, "ops") == 0) {
        return "ops";
    }
    if (strcmp(token, "space") == 0) {
        return "space";
    }
    return NULL;
}

bool in_metric_bounds(const char *field, int64_t value)
{
    if (field == NULL) {
        return false;
    }
    if (strcmp(field, "n") == 0) {
        return value >= 1 && value <= MAX_N;
    }
    if (strcmp(field, "ops") == 0) {
        return value >= 0 && value <= MAX_OPS;
    }
    if (strcmp(field, "space") == 0) {
        return value >= 0 && value <= MAX_SPACE;
    }
    return false;
}
