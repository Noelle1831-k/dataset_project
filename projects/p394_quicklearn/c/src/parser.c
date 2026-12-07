#include "app.h"

static bool is_sep(char ch) {
    if (ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n') {
        return true;
    }
    return false;
}

void copy_str(char *dst, size_t size, const char *src) {
    if (size == 0) {
        return;
    }
    snprintf(dst, size, "%s", src);
}

int tokenize_line(char *line, char *tokens[], int max_tokens) {
    int n = 0;
    size_t i = 0;
    size_t len = strlen(line);
    while (i < len) {
        while (i < len && is_sep(line[i])) {
            i += 1;
        }
        if (i >= len) {
            break;
        }
        if (n >= max_tokens) {
            break;
        }
        tokens[n] = &line[i];
        n += 1;
        while (i < len && !is_sep(line[i])) {
            i += 1;
        }
        if (i < len) {
            line[i] = '\0';
            i += 1;
        }
    }
    return n;
}

bool parse_int(const char *tok, int *out) {
    if (tok == NULL) {
        return false;
    }
    size_t len = strlen(tok);
    if (len == 0 || len > 9) {
        return false;
    }
    size_t i = 0;
    if (tok[0] == '+' || tok[0] == '-') {
        i = 1;
    }
    if (i >= len) {
        return false;
    }
    size_t k = i;
    while (k < len) {
        if (tok[k] < '0' || tok[k] > '9') {
            return false;
        }
        k += 1;
    }
    long value = strtol(tok, NULL, 10);
    *out = (int)value;
    return true;
}

bool parse_range(const char *tok, int lo, int hi, int *out) {
    int value = 0;
    if (!parse_int(tok, &value)) {
        return false;
    }
    if (value < lo || value > hi) {
        return false;
    }
    *out = value;
    return true;
}

bool parse_id(const char *tok, char *out) {
    if (tok == NULL) {
        return false;
    }
    size_t len = strlen(tok);
    if (len == 0 || len > (size_t)ID_MAX) {
        return false;
    }
    size_t i = 0;
    while (i < len) {
        char ch = tok[i];
        bool alnum = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z') ||
                     (ch >= '0' && ch <= '9');
        if (!(alnum || ch == '_' || ch == '-')) {
            return false;
        }
        i += 1;
    }
    copy_str(out, ID_MAX + 1, tok);
    return true;
}

bool parse_category(const char *tok, char *out) {
    if (tok == NULL) {
        return false;
    }
    size_t len = strlen(tok);
    if (len == 0 || len > (size_t)ID_MAX) {
        return false;
    }
    size_t i = 0;
    while (i < len) {
        char ch = tok[i];
        bool alnum = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z') ||
                     (ch >= '0' && ch <= '9');
        if (!(alnum || ch == '_')) {
            return false;
        }
        i += 1;
    }
    copy_str(out, ID_MAX + 1, tok);
    return true;
}

bool join_title(char *tokens[], int count, int start, char *out) {
    out[0] = '\0';
    size_t used = 0;
    int i = start;
    while (i < count) {
        size_t need = strlen(tokens[i]);
        if (used > 0) {
            need += 1;
        }
        if (used + need > (size_t)TITLE_MAX) {
            return false;
        }
        if (used > 0) {
            out[used] = ' ';
            used += 1;
        }
        size_t j = 0;
        while (tokens[i][j] != '\0') {
            out[used] = tokens[i][j];
            used += 1;
            j += 1;
        }
        out[used] = '\0';
        i += 1;
    }
    return used > 0;
}
