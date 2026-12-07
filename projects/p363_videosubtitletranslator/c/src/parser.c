#include "app.h"

int tokenize(char *line, Tokens *t)
{
    int n = 0;
    char *p = line;
    t->count = 0;
    while (*p != '\0') {
        while (*p == ' ' || *p == '\t' || *p == '\r' || *p == '\n') {
            p++;
        }
        if (*p == '\0') {
            break;
        }
        if (n >= MAX_TOKENS) {
            break;
        }
        t->items[n] = p;
        n++;
        while (*p != '\0' && *p != ' ' && *p != '\t' && *p != '\r' && *p != '\n') {
            p++;
        }
        if (*p != '\0') {
            *p = '\0';
            p++;
        }
    }
    t->count = n;
    return n;
}

int valid_id(const char *value)
{
    size_t len = strlen(value);
    if (len == 0 || len > MAX_ID) {
        return 0;
    }
    for (size_t i = 0; i < len; i++) {
        char ch = value[i];
        if ((ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z') ||
            (ch >= '0' && ch <= '9') || ch == '_' || ch == '-') {
            continue;
        }
        return 0;
    }
    return 1;
}

int valid_lang(const char *value)
{
    size_t len = strlen(value);
    if (len < 2 || len > MAX_LANG) {
        return 0;
    }
    for (size_t i = 0; i < len; i++) {
        if (value[i] < 'a' || value[i] > 'z') {
            return 0;
        }
    }
    return 1;
}

int valid_text(const char *value)
{
    size_t len = strlen(value);
    if (len == 0 || len > MAX_TEXT) {
        return 0;
    }
    for (size_t i = 0; i < len; i++) {
        unsigned char ch = (unsigned char)value[i];
        if (ch < 32 || ch > 126) {
            return 0;
        }
    }
    return 1;
}

const char *parse_uint(const char *token, int low, int high, int *out)
{
    long value = 0;
    if (token == NULL || *token == '\0') {
        return "ARG";
    }
    for (const char *p = token; *p != '\0'; p++) {
        if (*p < '0' || *p > '9') {
            return "ARG";
        }
        value = value * 10 + (long)(*p - '0');
        if (value > 2147483647L) {
            return "RANGE";
        }
    }
    if (value < (long)low || value > (long)high) {
        return "RANGE";
    }
    *out = (int)value;
    return NULL;
}

int parse_text(const Tokens *t, int start, char *buf)
{
    int used = 0;
    buf[0] = '\0';
    if (start >= t->count) {
        return 0;
    }
    for (int i = start; i < t->count; i++) {
        size_t len = strlen(t->items[i]);
        if (i > start) {
            if (used + 1 >= MAX_TEXT + 1) {
                return 0;
            }
            buf[used] = ' ';
            used++;
        }
        if (used + (int)len >= MAX_TEXT + 1) {
            return 0;
        }
        memcpy(buf + used, t->items[i], len + 1);
        used += (int)len;
    }
    if (!valid_text(buf)) {
        return 0;
    }
    return 1;
}

void out_init(Output *o)
{
    o->count = 0;
}

void out_add(Output *o, const char *fmt, ...)
{
    va_list args;
    if (o->count >= OUT_LINES) {
        return;
    }
    va_start(args, fmt);
    vsnprintf(o->lines[o->count], OUT_WIDTH, fmt, args);
    va_end(args);
    o->count++;
}

void out_err(Output *o, const char *code)
{
    out_add(o, "ERR %s", code);
}
