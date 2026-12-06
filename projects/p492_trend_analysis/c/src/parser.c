#include "app.h"

const char *CATEGORIES[8] = {
    "politics", "sports", "entertainment", "technology",
    "business", "health", "science", "world"
};

static int is_space_char(char ch) {
    return ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n' || ch == '\v' || ch == '\f';
}

void tokens_init(Tokens *tokens) {
    tokens->parts = NULL;
    tokens->count = 0;
    tokens->cap = 0;
}

void tokens_free(Tokens *tokens) {
    size_t idx = 0;
    while (idx < tokens->count) {
        free(tokens->parts[idx]);
        idx += 1;
    }
    free(tokens->parts);
    tokens->parts = NULL;
    tokens->count = 0;
    tokens->cap = 0;
}

static void tokens_push(Tokens *tokens, const char *start, size_t length) {
    if (tokens->count == tokens->cap) {
        size_t next = tokens->cap == 0 ? 8 : tokens->cap * 2;
        char **grown = (char **)realloc(tokens->parts, next * sizeof(char *));
        if (grown == NULL) {
            return;
        }
        tokens->parts = grown;
        tokens->cap = next;
    }
    char *copy = (char *)malloc(length + 1);
    if (copy == NULL) {
        return;
    }
    memcpy(copy, start, length);
    copy[length] = '\0';
    tokens->parts[tokens->count] = copy;
    tokens->count += 1;
}

int tokenize(const char *line, Tokens *tokens) {
    tokens->count = 0;
    size_t pos = 0;
    while (line[pos] != '\0') {
        while (is_space_char(line[pos])) {
            pos += 1;
        }
        if (line[pos] == '\0') {
            break;
        }
        size_t start = pos;
        while (line[pos] != '\0' && !is_space_char(line[pos])) {
            pos += 1;
        }
        tokens_push(tokens, line + start, pos - start);
    }
    return tokens->count > 0;
}

enum IntStatus classify_int(const char *tok, long long lo, long long hi, long long *out) {
    if (tok == NULL || tok[0] == '\0') {
        return INT_BAD;
    }
    size_t pos = 0;
    long long sign = 1;
    if (tok[0] == '-') {
        sign = -1;
        pos = 1;
    } else if (tok[0] == '+') {
        return INT_BAD;
    }
    if (tok[pos] == '\0') {
        return INT_BAD;
    }
    size_t digits = strlen(tok) - pos;
    if (digits > 12) {
        return INT_BAD;
    }
    long long acc = 0;
    while (tok[pos] != '\0') {
        char ch = tok[pos];
        if (ch < '0' || ch > '9') {
            return INT_BAD;
        }
        acc = acc * 10 + (ch - '0');
        pos += 1;
    }
    acc = acc * sign;
    if (acc < lo || acc > hi) {
        return INT_RANGE;
    }
    *out = acc;
    return INT_OK;
}

int valid_id(const char *tok) {
    if (tok == NULL) {
        return 0;
    }
    size_t n = strlen(tok);
    if (n < 1 || n > ID_MAX) {
        return 0;
    }
    size_t idx = 0;
    while (idx < n) {
        char ch = tok[idx];
        int alnum = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z') || (ch >= '0' && ch <= '9');
        if (!alnum && ch != '_' && ch != '-') {
            return 0;
        }
        idx += 1;
    }
    return 1;
}

int valid_topic(const char *tok) {
    if (tok == NULL) {
        return 0;
    }
    size_t n = strlen(tok);
    if (n < 1 || n > TOPIC_MAX) {
        return 0;
    }
    size_t idx = 0;
    while (idx < n) {
        int code = (int)(unsigned char)tok[idx];
        if (code < 33 || code > 126) {
            return 0;
        }
        idx += 1;
    }
    return 1;
}

int valid_category(const char *tok) {
    if (tok == NULL) {
        return 0;
    }
    int idx = 0;
    while (idx < 8) {
        if (strcmp(tok, CATEGORIES[idx]) == 0) {
            return 1;
        }
        idx += 1;
    }
    return 0;
}

long long trunc_div(long long num, long long den) {
    if (den == 0) {
        return 0;
    }
    if (num < 0) {
        return -((-num) / den);
    }
    return num / den;
}

char *text_dup(const char *text) {
    size_t n = strlen(text);
    char *copy = (char *)malloc(n + 1);
    if (copy == NULL) {
        return NULL;
    }
    memcpy(copy, text, n + 1);
    return copy;
}

char *fmt_alloc(const char *fmt, ...) {
    va_list ap;
    va_list copy;
    va_start(ap, fmt);
    va_copy(copy, ap);
    int need = vsnprintf(NULL, 0, fmt, copy);
    va_end(copy);
    if (need < 0) {
        va_end(ap);
        return text_dup("ERR ARGS");
    }
    char *out = (char *)malloc((size_t)need + 1);
    if (out != NULL) {
        vsnprintf(out, (size_t)need + 1, fmt, ap);
    }
    va_end(ap);
    return out;
}

void buf_init(Buf *buf) {
    buf->data = NULL;
    buf->len = 0;
    buf->cap = 0;
}

void buf_free(Buf *buf) {
    free(buf->data);
    buf->data = NULL;
    buf->len = 0;
    buf->cap = 0;
}

static void buf_reserve(Buf *buf, size_t extra) {
    size_t need = buf->len + extra + 1;
    if (need <= buf->cap) {
        return;
    }
    size_t next = buf->cap == 0 ? 64 : buf->cap;
    while (next < need) {
        next = next * 2;
    }
    char *grown = (char *)realloc(buf->data, next);
    if (grown == NULL) {
        return;
    }
    buf->data = grown;
    buf->cap = next;
}

void buf_append(Buf *buf, const char *text) {
    size_t n = strlen(text);
    buf_reserve(buf, n);
    if (buf->data == NULL) {
        return;
    }
    memcpy(buf->data + buf->len, text, n);
    buf->len += n;
    buf->data[buf->len] = '\0';
}

void buf_appendf(Buf *buf, const char *fmt, ...) {
    va_list ap;
    va_list copy;
    va_start(ap, fmt);
    va_copy(copy, ap);
    int need = vsnprintf(NULL, 0, fmt, copy);
    va_end(copy);
    if (need >= 0) {
        buf_reserve(buf, (size_t)need);
        if (buf->data != NULL) {
            vsnprintf(buf->data + buf->len, buf->cap - buf->len, fmt, ap);
            buf->len += (size_t)need;
        }
    }
    va_end(ap);
}

char *buf_take(Buf *buf) {
    if (buf->data == NULL) {
        buf->data = text_dup("");
    }
    char *out = buf->data;
    buf->data = NULL;
    buf->len = 0;
    buf->cap = 0;
    return out;
}
