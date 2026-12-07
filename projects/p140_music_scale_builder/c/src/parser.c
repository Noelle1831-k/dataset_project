#include "app.h"

static void flush_token(Tokens *out, int *len) {
    if (*len <= 0) {
        *len = 0;
        return;
    }
    if (out->ntok >= MAX_TOKENS) {
        *len = 0;
        return;
    }
    int store = *len < MAX_TOKEN ? *len : MAX_TOKEN;
    out->tok[out->ntok][store] = '\0';
    out->ntok += 1;
    *len = 0;
}

int io_tokenize(const char *line, Tokens *out) {
    int len = 0;
    out->ntok = 0;
    const char *p = line;
    while (*p != '\0') {
        unsigned char ch = (unsigned char)*p;
        if (ch <= 32) {
            flush_token(out, &len);
        } else {
            if (len < MAX_TOKEN && out->ntok < MAX_TOKENS) {
                out->tok[out->ntok][len] = (char)ch;
            }
            len += 1;
        }
        p += 1;
    }
    flush_token(out, &len);
    return out->ntok;
}

int parse_int_token(const char *text, int *value) {
    int length = (int)strlen(text);
    if (length == 0 || length > INT_CHARS) {
        return 0;
    }
    int sign = 1;
    int start = 0;
    if (text[0] == '+' || text[0] == '-') {
        if (text[0] == '-') {
            sign = -1;
        }
        start = 1;
    }
    if (start >= length) {
        return 0;
    }
    long acc = 0;
    for (int index = start; index < length; index += 1) {
        char ch = text[index];
        if (ch < '0' || ch > '9') {
            return 0;
        }
        acc = acc * 10 + (long)(ch - '0');
        if (acc > INT_LIMIT + 1) {
            return 0;
        }
    }
    *value = (int)(sign * acc);
    return 1;
}

int valid_id(const char *text) {
    int length = (int)strlen(text);
    if (length == 0 || length > MAX_ID) {
        return 0;
    }
    for (int index = 0; index < length; index += 1) {
        char ch = text[index];
        bool lower = ch >= 'a' && ch <= 'z';
        bool digit = ch >= '0' && ch <= '9';
        bool underscore = ch == '_';
        if (!lower && !digit && !underscore) {
            return 0;
        }
    }
    return 1;
}

void out_err(const char *code) {
    printf("ERR %s\n", code);
}

const char *cli_id(const Tokens *t, int index, const char **err) {
    if (index >= t->ntok || !valid_id(t->tok[index])) {
        *err = "SYNTAX";
        return "";
    }
    return t->tok[index];
}

int cli_int(const Tokens *t, int index, const char **err) {
    int value = 0;
    if (index >= t->ntok || !parse_int_token(t->tok[index], &value)) {
        *err = "SYNTAX";
        return 0;
    }
    return value;
}

int cli_ranged(const Tokens *t, int index, int low, int high, const char **err) {
    int value = 0;
    if (index >= t->ntok || !parse_int_token(t->tok[index], &value)) {
        *err = "SYNTAX";
        return 0;
    }
    if (value < low || value > high) {
        *err = "DOMAIN";
        return 0;
    }
    return value;
}
