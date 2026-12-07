#include "app.h"

static void copy_text(char *dst, const char *src, int cap) {
    int i = 0;
    while (src[i] != '\0' && i < cap - 1) {
        dst[i] = src[i];
        i += 1;
    }
    dst[i] = '\0';
}

int tokenize_line(const char *line, Tokens *out) {
    int i = 0;
    int n = 0;
    while (line[i] != '\0') {
        char c = line[i];
        if (c == ' ' || c == '\t' || c == '\r') {
            i += 1;
            continue;
        }
        int start = i;
        while (line[i] != '\0' && line[i] != ' ' && line[i] != '\t' && line[i] != '\r') {
            i += 1;
        }
        if (n < MAX_TOKENS) {
            int len = i - start;
            if (len > MAX_TOKEN - 1) {
                len = MAX_TOKEN - 1;
            }
            int k = 0;
            while (k < len) {
                out->tok[n][k] = line[start + k];
                k += 1;
            }
            out->tok[n][k] = '\0';
        }
        n += 1;
    }
    out->count = n;
    return n;
}

int line_blank(const char *line) {
    Tokens t;
    tokenize_line(line, &t);
    return t.count == 0;
}

int line_comment(const char *line) {
    Tokens t;
    tokenize_line(line, &t);
    if (t.count == 0) {
        return 0;
    }
    return t.tok[0][0] == '#';
}

static int id_char(char c) {
    if (c >= 'a' && c <= 'z') {
        return 1;
    }
    if (c >= 'A' && c <= 'Z') {
        return 1;
    }
    if (c >= '0' && c <= '9') {
        return 1;
    }
    if (c == '_' || c == '-') {
        return 1;
    }
    return 0;
}

const char *parse_id_tok(const char *text, char *out) {
    int len = (int)strlen(text);
    if (len == 0 || len > 24) {
        return "ID";
    }
    int i = 0;
    while (i < len) {
        if (!id_char(text[i])) {
            return "ID";
        }
        i += 1;
    }
    copy_text(out, text, MAX_NAME);
    return NULL;
}

const char *parse_kind_tok(const char *text, char *out) {
    char low[MAX_TOKEN];
    int len = (int)strlen(text);
    if (len > MAX_TOKEN - 1) {
        len = MAX_TOKEN - 1;
    }
    int i = 0;
    while (i < len) {
        char c = text[i];
        if (c >= 'A' && c <= 'Z') {
            c = (char)(c - 'A' + 'a');
        }
        low[i] = c;
        i += 1;
    }
    low[len] = '\0';
    if (strcmp(low, "income") == 0) {
        copy_text(out, "income", MAX_NAME);
        return NULL;
    }
    if (strcmp(low, "expense") == 0) {
        copy_text(out, "expense", MAX_NAME);
        return NULL;
    }
    return "KIND";
}

static int scan_digits(const char *text, long long *value) {
    int len = (int)strlen(text);
    if (len == 0) {
        return 0;
    }
    int start = 0;
    if (text[0] == '+') {
        start = 1;
    }
    if (start >= len) {
        return 0;
    }
    *value = 0;
    int i = start;
    while (i < len) {
        char c = text[i];
        if (c < '0' || c > '9') {
            return 0;
        }
        *value = *value * 10 + (c - '0');
        if (*value > 1000000000LL) {
            return 0;
        }
        i += 1;
    }
    return 1;
}

const char *parse_amount_tok(const char *text, int *out) {
    long long value = 0;
    if (!scan_digits(text, &value)) {
        return "RANGE";
    }
    if (value < MIN_AMOUNT || value > MAX_AMOUNT) {
        return "RANGE";
    }
    *out = (int)value;
    return NULL;
}

const char *parse_prio_tok(const char *text, int *out) {
    long long value = 0;
    if (!scan_digits(text, &value)) {
        return "RANGE";
    }
    if (value < MIN_PRIO || value > MAX_PRIO) {
        return "RANGE";
    }
    *out = (int)value;
    return NULL;
}

const char *parse_count_tok(const char *text, int upper, int *out) {
    int len = (int)strlen(text);
    if (len == 0) {
        return "ARG";
    }
    long long value = 0;
    int i = 0;
    while (i < len) {
        char c = text[i];
        if (c < '0' || c > '9') {
            return "ARG";
        }
        value = value * 10 + (c - '0');
        if (value > 1000000000LL) {
            return "ARG";
        }
        i += 1;
    }
    if (value < 1 || value > upper) {
        return "RANGE";
    }
    *out = (int)value;
    return NULL;
}

const char *parse_cat_tok(const char *text, char *out) {
    int len = (int)strlen(text);
    if (len == 0 || len > 24) {
        return "ID";
    }
    int i = 0;
    while (i < len) {
        if (!id_char(text[i])) {
            return "ID";
        }
        i += 1;
    }
    copy_text(out, text, MAX_NAME);
    return NULL;
}

const char *parse_selector_tok(const char *text, char *out) {
    char low[MAX_TOKEN];
    int len = (int)strlen(text);
    if (len > MAX_TOKEN - 1) {
        len = MAX_TOKEN - 1;
    }
    int i = 0;
    while (i < len) {
        char c = text[i];
        if (c >= 'A' && c <= 'Z') {
            c = (char)(c - 'A' + 'a');
        }
        low[i] = c;
        i += 1;
    }
    low[len] = '\0';
    if (strcmp(low, "all") == 0 || strcmp(low, "*") == 0) {
        copy_text(out, "ALL", MAX_NAME);
        return NULL;
    }
    if (strcmp(low, "income") == 0 || strcmp(low, "expense") == 0) {
        copy_text(out, low, MAX_NAME);
        return NULL;
    }
    return "KIND";
}
