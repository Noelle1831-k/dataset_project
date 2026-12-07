#include "app.h"

#include <stdarg.h>

char g_error[24] = "";

int fail(const char *code) {
    snprintf(g_error, sizeof(g_error), "%s", code);
    return 0;
}

void buf_init(Buffer *buf) {
    buf->len = 0;
    buf->text[0] = '\0';
}

void buf_add(Buffer *buf, const char *fmt, ...) {
    va_list ap;
    char line[512];
    size_t n = 0;
    va_start(ap, fmt);
    vsnprintf(line, sizeof(line), fmt, ap);
    va_end(ap);
    n = strlen(line);
    if (buf->len + n + 2 >= BUF_MAX) {
        return;
    }
    memcpy(buf->text + buf->len, line, n);
    buf->len += n;
    buf->text[buf->len] = '\n';
    buf->len += 1;
    buf->text[buf->len] = '\0';
}

static int is_space(char ch) {
    if (ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n') {
        return 1;
    }
    return 0;
}

void parse_tokens(char *line, Tokens *toks) {
    char *p = line;
    toks->count = 0;
    while (*p != '\0') {
        while (*p != '\0' && is_space(*p)) {
            p += 1;
        }
        if (*p == '\0') {
            break;
        }
        if (toks->count >= TOKEN_MAX) {
            break;
        }
        toks->items[toks->count] = p;
        toks->count += 1;
        while (*p != '\0' && !is_space(*p)) {
            p += 1;
        }
        if (*p != '\0') {
            *p = '\0';
            p += 1;
        }
    }
}

int need(const Tokens *toks, int count) {
    if (toks->count != count) {
        return fail("SYNTAX");
    }
    return 1;
}

int parse_int(const char *tok, ll *out) {
    size_t i = 0;
    ll sign = 1;
    ll total = 0;
    if (tok[0] == '-') {
        sign = -1;
        i = 1;
    } else if (tok[0] == '+') {
        i = 1;
    }
    if (tok[i] == '\0') {
        return 0;
    }
    while (tok[i] != '\0') {
        char ch = tok[i];
        if (ch < '0' || ch > '9') {
            return 0;
        }
        total = total * 10 + (ll)(ch - '0');
        if (total > INT_LIMIT) {
            return 0;
        }
        i += 1;
    }
    *out = sign * total;
    return 1;
}

int arg_int(const Tokens *toks, int index, ll *out) {
    if (index >= toks->count) {
        return fail("SYNTAX");
    }
    if (!parse_int(toks->items[index], out)) {
        return fail("ARG");
    }
    return 1;
}

int in_range(ll value, ll lo, ll hi) {
    if (value < lo || value > hi) {
        return fail("DOMAIN");
    }
    return 1;
}

int arg_range(const Tokens *toks, int index, ll lo, ll hi, ll *out) {
    if (!arg_int(toks, index, out)) {
        return 0;
    }
    return in_range(*out, lo, hi);
}

int get_word(const Tokens *toks, int index, int upper, char *dst, size_t cap) {
    size_t i = 0;
    const char *tok = NULL;
    if (index >= toks->count) {
        return fail("SYNTAX");
    }
    tok = toks->items[index];
    if (strlen(tok) == 0 || strlen(tok) >= cap) {
        return fail("ARG");
    }
    if (strlen(tok) > MAX_SKU) {
        return fail("ARG");
    }
    while (tok[i] != '\0') {
        char ch = tok[i];
        int digit = ch >= '0' && ch <= '9';
        int lower = ch >= 'a' && ch <= 'z';
        int capital = ch >= 'A' && ch <= 'Z';
        if (ch == '_') {
            i += 1;
            continue;
        }
        if (upper) {
            if (!digit && !capital) {
                return fail("ARG");
            }
        } else if (!digit && !lower && !capital) {
            return fail("ARG");
        }
        i += 1;
    }
    snprintf(dst, cap, "%s", tok);
    return 1;
}
