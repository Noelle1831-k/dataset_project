#include "app.h"

void out_add(Out *out, const char *line) {
    if (out->count >= MAX_OUT) {
        return;
    }
    snprintf(out->lines[out->count], OUT_LINE, "%s", line);
    out->count += 1;
}

int parser_tokenize(const char *line, char toks[MAX_TOKENS][TOKEN_MAX], int max_tokens) {
    int count = 0;
    int used = 0;
    bool overflow = false;
    char buf[TOKEN_MAX];
    size_t i = 0;
    while (line[i] != '\0') {
        char ch = line[i];
        if (ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n') {
            if (used > 0) {
                if (overflow) {
                    snprintf(toks[count], TOKEN_MAX, "!OVERFLOW");
                } else {
                    buf[used] = '\0';
                    snprintf(toks[count], TOKEN_MAX, "%s", buf);
                }
                count += 1;
                used = 0;
                overflow = false;
                if (count >= max_tokens - 1) {
                    snprintf(toks[count], TOKEN_MAX, "!OVERFLOW");
                    count += 1;
                    return count;
                }
            }
        } else if (used < TOKEN_MAX - 1) {
            buf[used] = ch;
            used += 1;
        } else {
            overflow = true;
        }
        i += 1;
    }
    if (used > 0) {
        if (overflow) {
            snprintf(toks[count], TOKEN_MAX, "!OVERFLOW");
        } else {
            buf[used] = '\0';
            snprintf(toks[count], TOKEN_MAX, "%s", buf);
        }
        count += 1;
    }
    return count;
}

bool parser_parse_int(const char *text, long long *value) {
    if (text == NULL || text[0] == '\0') {
        return false;
    }
    long long sign = 1;
    size_t i = 0;
    if (text[0] == '+' || text[0] == '-') {
        if (text[0] == '-') {
            sign = -1;
        }
        i = 1;
        if (text[1] == '\0') {
            return false;
        }
    }
    long long total = 0;
    while (text[i] != '\0') {
        char c = text[i];
        if (c < '0' || c > '9') {
            return false;
        }
        total = total * 10 + (c - '0');
        if (total > 100000000) {
            return false;
        }
        i += 1;
    }
    *value = sign * total;
    return true;
}

bool parser_parse_range(const char *text, int low, int high, int *value) {
    long long parsed = 0;
    if (!parser_parse_int(text, &parsed)) {
        return false;
    }
    if (parsed < low || parsed > high) {
        return false;
    }
    *value = (int)parsed;
    return true;
}

bool parser_is_ident(const char *text) {
    if (text == NULL || text[0] == '\0' || strlen(text) > 12) {
        return false;
    }
    char head = text[0];
    if (!((head >= 'a' && head <= 'z') || (head >= 'A' && head <= 'Z') || head == '_')) {
        return false;
    }
    size_t i = 1;
    while (text[i] != '\0') {
        char ch = text[i];
        if (!((ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z') ||
              (ch >= '0' && ch <= '9') || ch == '_')) {
            return false;
        }
        i += 1;
    }
    return true;
}

bool parser_is_mission(const char *text) {
    if (text == NULL || text[0] == '\0' || strlen(text) > 16) {
        return false;
    }
    size_t i = 0;
    while (text[i] != '\0') {
        char ch = text[i];
        if (!((ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z') ||
              (ch >= '0' && ch <= '9') || ch == '_')) {
            return false;
        }
        i += 1;
    }
    return true;
}

bool parser_in_set(const char *text, const char *const *allowed, int count) {
    int i = 0;
    while (i < count) {
        if (strcmp(text, allowed[i]) == 0) {
            return true;
        }
        i += 1;
    }
    return false;
}
