#include "app.h"

#include <stdarg.h>

static int is_space(char ch)
{
    return ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n' || ch == '\v' || ch == '\f';
}

static int is_digit(char ch)
{
    return ch >= '0' && ch <= '9';
}

int tokenize(const char *line, char *scratch, char **tokens, int max_tokens)
{
    int count = 0;
    int len = 0;
    int in_token = 0;
    int i = 0;
    while (line[i] != '\0') {
        char ch = line[i];
        if (is_space(ch)) {
            if (in_token) {
                scratch[len] = '\0';
                len += 1;
                in_token = 0;
            }
            i += 1;
            continue;
        }
        if (!in_token) {
            if (count >= max_tokens) {
                break;
            }
            tokens[count] = scratch + len;
            count += 1;
            in_token = 1;
        }
        scratch[len] = ch;
        len += 1;
        i += 1;
    }
    if (in_token) {
        scratch[len] = '\0';
    }
    return count;
}

int parse_int(const char *tok, int *out)
{
    int sign = 1;
    int idx = 0;
    int len;
    int value = 0;
    int i;
    if (tok == NULL || tok[0] == '\0') {
        return 0;
    }
    if (tok[0] == '-') {
        sign = -1;
        idx = 1;
    } else if (tok[0] == '+') {
        idx = 1;
    }
    len = (int)strlen(tok) - idx;
    if (len <= 0 || len > 7) {
        return 0;
    }
    for (i = idx; tok[i] != '\0'; i += 1) {
        if (!is_digit(tok[i])) {
            return 0;
        }
        value = value * 10 + (tok[i] - '0');
    }
    if (value > 1000000) {
        return 0;
    }
    *out = sign * value;
    return 1;
}

int valid_id(const char *tok)
{
    size_t i;
    size_t len;
    char head;
    if (tok == NULL) {
        return 0;
    }
    len = strlen(tok);
    if (len == 0 || len > 15) {
        return 0;
    }
    head = tok[0];
    if (!((head >= 'a' && head <= 'z') || (head >= 'A' && head <= 'Z') || head == '_')) {
        return 0;
    }
    for (i = 0; i < len; i += 1) {
        char ch = tok[i];
        if ((ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z') || is_digit(ch)) {
            continue;
        }
        if (ch == '_' || ch == '-') {
            continue;
        }
        return 0;
    }
    return 1;
}

void upper_copy(const char *src, char *dst, int cap)
{
    int i = 0;
    if (cap <= 0) {
        return;
    }
    while (src[i] != '\0' && i < cap - 1) {
        char ch = src[i];
        if (ch >= 'a' && ch <= 'z') {
            dst[i] = (char)(ch - 32);
        } else {
            dst[i] = ch;
        }
        i += 1;
    }
    dst[i] = '\0';
}

int sb_add(char *out, int cap, int used, const char *fmt, ...)
{
    va_list args;
    int written;
    if (cap <= 0) {
        return used;
    }
    if (used >= cap) {
        return cap - 1;
    }
    va_start(args, fmt);
    written = vsnprintf(out + used, (size_t)(cap - used), fmt, args);
    va_end(args);
    if (written < 0) {
        return used;
    }
    if (written >= cap - used) {
        return cap - 1;
    }
    return used + written;
}
