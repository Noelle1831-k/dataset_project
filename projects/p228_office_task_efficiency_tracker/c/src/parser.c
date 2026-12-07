#include "app.h"

static bool is_space_char(char ch)
{
    return ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n';
}

int tokenize_line(const char *line, char tokens[MAX_TOKENS][MAX_TOKEN + 1])
{
    int count = 0;
    int i = 0;
    while (line[i] != '\0' && count < MAX_TOKENS) {
        while (is_space_char(line[i])) {
            i += 1;
        }
        if (line[i] == '\0') {
            break;
        }
        int len = 0;
        while (line[i] != '\0' && !is_space_char(line[i])) {
            if (len < MAX_TOKEN) {
                tokens[count][len] = line[i];
                len += 1;
            }
            i += 1;
        }
        tokens[count][len] = '\0';
        count += 1;
    }
    return count;
}

bool is_word(const char *token)
{
    int len = 0;
    while (token[len] != '\0') {
        len += 1;
    }
    if (len == 0 || len > MAX_WORD) {
        return false;
    }
    int i = 0;
    while (i < len) {
        char ch = token[i];
        bool lower = ch >= 'a' && ch <= 'z';
        bool upper = ch >= 'A' && ch <= 'Z';
        bool digit = ch >= '0' && ch <= '9';
        if (!lower && !upper && !digit && ch != '_' && ch != '.' && ch != '-') {
            return false;
        }
        i += 1;
    }
    return true;
}

bool parse_integer(const char *token, long long *out)
{
    int len = 0;
    while (token[len] != '\0') {
        len += 1;
    }
    if (len == 0 || len > 12) {
        return false;
    }
    int i = 0;
    int sign = 1;
    if (token[0] == '-') {
        sign = -1;
        i = 1;
    } else if (token[0] == '+') {
        i = 1;
    }
    if (i >= len) {
        return false;
    }
    long long total = 0;
    while (i < len) {
        char ch = token[i];
        if (ch < '0' || ch > '9') {
            return false;
        }
        total = total * 10 + (ch - '0');
        if (total > MAX_INT_VALUE) {
            return false;
        }
        i += 1;
    }
    *out = total * sign;
    return true;
}

bool parse_nonneg(const char *token, int *out)
{
    long long value = 0;
    if (!parse_integer(token, &value)) {
        return false;
    }
    if (value < 0) {
        return false;
    }
    *out = (int)value;
    return true;
}

bool parse_positive(const char *token, int *out)
{
    long long value = 0;
    if (!parse_integer(token, &value)) {
        return false;
    }
    if (value <= 0) {
        return false;
    }
    *out = (int)value;
    return true;
}

bool parse_filter(const char *token, bool *wildcard)
{
    if (strcmp(token, "*") == 0) {
        *wildcard = true;
        return true;
    }
    if (is_word(token)) {
        *wildcard = false;
        return true;
    }
    return false;
}

void outcome_init(Outcome *out)
{
    out->ok = false;
    out->code[0] = '\0';
    out->nlines = 0;
    out->keep_frame = false;
}

void outcome_add(Outcome *out, const char *line)
{
    if (out->nlines >= MAX_LINES) {
        return;
    }
    strncpy(out->lines[out->nlines], line, MAX_LINE_LEN - 1);
    out->lines[out->nlines][MAX_LINE_LEN - 1] = '\0';
    out->nlines += 1;
}

void outcome_ok(Outcome *out, const char *line)
{
    out->ok = true;
    out->code[0] = '\0';
    out->nlines = 0;
    outcome_add(out, line);
}

void outcome_err(Outcome *out, const char *code)
{
    out->ok = false;
    out->nlines = 0;
    strncpy(out->code, code, sizeof(out->code) - 1);
    out->code[sizeof(out->code) - 1] = '\0';
}
