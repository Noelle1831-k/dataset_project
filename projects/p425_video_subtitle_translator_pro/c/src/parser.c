#include "app.h"

int is_digit(char ch) {
    return ch >= '0' && ch <= '9';
}

int tokenize(char *line, char **tokens, int max_tokens) {
    int count = 0;
    char *p = line;
    while (*p != '\0') {
        while (*p == ' ' || *p == '\t' || *p == '\r' || *p == '\n') {
            p += 1;
        }
        if (*p == '\0') {
            break;
        }
        if (count >= max_tokens) {
            break;
        }
        tokens[count] = p;
        count += 1;
        while (*p != '\0' && *p != ' ' && *p != '\t' && *p != '\r' && *p != '\n') {
            p += 1;
        }
        if (*p != '\0') {
            *p = '\0';
            p += 1;
        }
    }
    return count;
}

int parse_int(const char *tok, long long *out) {
    if (tok == NULL || tok[0] == '\0') {
        return 0;
    }
    size_t pos = 0;
    int negative = 0;
    if (tok[0] == '-') {
        negative = 1;
        pos = 1;
    }
    size_t len = strlen(tok);
    if (len <= pos || len - pos > 12) {
        return 0;
    }
    long long value = 0;
    for (size_t i = pos; i < len; i += 1) {
        if (!is_digit(tok[i])) {
            return 0;
        }
        value = value * 10 + (tok[i] - '0');
    }
    *out = negative ? -value : value;
    return 1;
}

int parse_index(const char *tok, int *out) {
    long long value = 0;
    if (!parse_int(tok, &value)) {
        return 0;
    }
    if (value < 0 || value > 255) {
        return 0;
    }
    *out = (int)value;
    return 1;
}

int valid_id(const char *tok) {
    if (tok == NULL || tok[0] == '\0') {
        return 0;
    }
    size_t len = strlen(tok);
    if (len > 16) {
        return 0;
    }
    for (size_t i = 0; i < len; i += 1) {
        char ch = tok[i];
        int ok = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z') || is_digit(ch) || ch == '_' || ch == '-';
        if (!ok) {
            return 0;
        }
    }
    return 1;
}

int valid_lang(const char *tok) {
    return strcmp(tok, "en") == 0 || strcmp(tok, "es") == 0 || strcmp(tok, "fr") == 0 || strcmp(tok, "de") == 0;
}

int valid_text(const char *text) {
    if (text == NULL || text[0] == '\0') {
        return 0;
    }
    size_t len = strlen(text);
    if (len > MAX_TEXT) {
        return 0;
    }
    for (size_t i = 0; i < len; i += 1) {
        int code = (int)(unsigned char)text[i];
        if (code < 32 || code > 126) {
            return 0;
        }
        if (text[i] == '|') {
            return 0;
        }
    }
    return 1;
}

int join_text(char **tokens, int start, int ntok, char *out) {
    if (start >= ntok) {
        return 0;
    }
    size_t total = 0;
    for (int i = start; i < ntok; i += 1) {
        total += strlen(tokens[i]);
        if (i > start) {
            total += 1;
        }
    }
    if (total > MAX_TEXT) {
        return 0;
    }
    size_t pos = 0;
    for (int i = start; i < ntok; i += 1) {
        if (i > start) {
            out[pos] = ' ';
            pos += 1;
        }
        size_t len = strlen(tokens[i]);
        memcpy(out + pos, tokens[i], len);
        pos += len;
    }
    out[pos] = '\0';
    return valid_text(out);
}
