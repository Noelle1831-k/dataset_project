#include "app.h"

#include <stdarg.h>

static int is_space(char ch)
{
    return ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n';
}

int tokenize_line(const char *line, char tokens[MAX_ARGS][MAX_TOKEN])
{
    int count = 0;
    int pos = 0;
    while (line[pos] != '\0') {
        while (line[pos] != '\0' && is_space(line[pos])) {
            pos += 1;
        }
        if (line[pos] == '\0') {
            break;
        }
        int len = 0;
        while (line[pos] != '\0' && !is_space(line[pos])) {
            if (len < MAX_TOKEN - 1) {
                tokens[count][len] = line[pos];
                len += 1;
            }
            pos += 1;
        }
        tokens[count][len] = '\0';
        count += 1;
        if (count >= MAX_ARGS) {
            break;
        }
    }
    return count;
}

int parse_integer(const char *token, long long *value)
{
    int pos = 0;
    int digits = 0;
    long long sign = 1;
    long long total = 0;
    if (token[0] == '\0') {
        return 0;
    }
    if (token[0] == '+' || token[0] == '-') {
        if (token[0] == '-') {
            sign = -1;
        }
        pos = 1;
    }
    if (token[pos] == '\0') {
        return 0;
    }
    while (token[pos] != '\0') {
        if (token[pos] < '0' || token[pos] > '9') {
            return 0;
        }
        digits += 1;
        if (digits > 10) {
            return 0;
        }
        total = total * 10 + (token[pos] - '0');
        pos += 1;
    }
    total *= sign;
    if (total > MAX_INT_ARG || total < -MAX_INT_ARG) {
        return 0;
    }
    *value = total;
    return 1;
}

int parse_non_negative(const char *token, long long *value)
{
    long long parsed = 0;
    if (!parse_integer(token, &parsed)) {
        return 0;
    }
    if (parsed < 0) {
        return 0;
    }
    *value = parsed;
    return 1;
}

static int ascii_alnum(char ch)
{
    if (ch >= 'A' && ch <= 'Z') {
        return 1;
    }
    if (ch >= 'a' && ch <= 'z') {
        return 1;
    }
    if (ch >= '0' && ch <= '9') {
        return 1;
    }
    return 0;
}

int valid_id(const char *token)
{
    size_t len = strlen(token);
    if (len == 0 || len > MAX_ID - 1) {
        return 0;
    }
    for (size_t i = 0; i < len; i += 1) {
        char ch = token[i];
        if (!ascii_alnum(ch) && ch != '_' && ch != '-') {
            return 0;
        }
    }
    return 1;
}

const char *canonical_type(const char *token)
{
    if (strcmp(token, "INF") == 0) {
        return "INF";
    }
    if (strcmp(token, "ARC") == 0) {
        return "ARC";
    }
    if (strcmp(token, "CAV") == 0) {
        return "CAV";
    }
    return NULL;
}

const char *err_line(const char *code)
{
    static char buffer[64];
    snprintf(buffer, sizeof(buffer), "ERR %s", code);
    return buffer;
}

void out_init(OutBuf *out, char *storage, int cap)
{
    out->data = storage;
    out->len = 0;
    out->cap = cap;
    if (cap > 0) {
        storage[0] = '\0';
    }
}

void out_emit(OutBuf *out, const char *line)
{
    int length = (int)strlen(line);
    if (out->len + length + 2 > out->cap) {
        return;
    }
    memcpy(out->data + out->len, line, (size_t)length);
    out->len += length;
    out->data[out->len] = '\n';
    out->len += 1;
    out->data[out->len] = '\0';
}

void out_format(OutBuf *out, const char *fmt, ...)
{
    char buffer[640];
    va_list args;
    va_start(args, fmt);
    vsnprintf(buffer, sizeof(buffer), fmt, args);
    va_end(args);
    out_emit(out, buffer);
}
