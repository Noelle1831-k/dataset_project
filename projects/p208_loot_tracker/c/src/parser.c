#include "app.h"

static const char *DIGITS = "0123456789";
static const char *TOKEN_EXTRA = "_-";
static const int MAX_DIGITS = 12;

int p_is_digit(char ch) {
    int i = 0;
    while (i < 10) {
        if (ch == DIGITS[i]) {
            return 1;
        }
        i += 1;
    }
    return 0;
}

int p_parse_int(const char *text, long long *out) {
    int len = (int)strlen(text);
    int start = 0;
    long long acc = 0;
    int seen = 0;
    int i = 0;
    if (len == 0) {
        return 0;
    }
    if (text[0] == '-') {
        start = 1;
    }
    if (start >= len) {
        return 0;
    }
    if (len - start > MAX_DIGITS) {
        return 0;
    }
    for (i = start; i < len; i += 1) {
        if (!p_is_digit(text[i])) {
            return 0;
        }
        acc = acc * 10 + (long long)(text[i] - '0');
        seen += 1;
    }
    if (seen == 0) {
        return 0;
    }
    *out = (start == 1) ? -acc : acc;
    return 1;
}

int p_is_token(const char *text) {
    int len = (int)strlen(text);
    int i = 0;
    if (len == 0 || len > 24) {
        return 0;
    }
    for (i = 0; i < len; i += 1) {
        char ch = text[i];
        if (p_is_digit(ch) || (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z')) {
            continue;
        }
        if (ch == TOKEN_EXTRA[0] || ch == TOKEN_EXTRA[1]) {
            continue;
        }
        return 0;
    }
    return 1;
}

int p_in_range(long long value, long long low, long long high) {
    return value >= low && value <= high;
}

int p_tokenize(const char *line, char (*tok)[TOK_LEN], int max_tok) {
    int count = 0;
    int used = 0;
    int i = 0;
    for (i = 0; line[i] != '\0'; i += 1) {
        char ch = line[i];
        if (ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n' || ch == '\v' || ch == '\f') {
            if (used > 0) {
                if (count < max_tok) {
                    tok[count][used] = '\0';
                    count += 1;
                }
                used = 0;
            }
            continue;
        }
        if (count < max_tok && used < TOK_LEN - 1) {
            tok[count][used] = ch;
            used += 1;
        }
    }
    if (used > 0 && count < max_tok) {
        tok[count][used] = '\0';
        count += 1;
    }
    return count;
}

int p_parse_fields(char (*tok)[TOK_LEN], int start, int count, long long *out) {
    int i = 0;
    for (i = 0; i < count; i += 1) {
        long long num = 0;
        if (!p_parse_int(tok[start + i], &num)) {
            return 0;
        }
        out[i] = num;
    }
    return 1;
}

void p_upper(char *text) {
    int i = 0;
    for (i = 0; text[i] != '\0'; i += 1) {
        if (text[i] >= 'a' && text[i] <= 'z') {
            text[i] = (char)(text[i] - 32);
        }
    }
}

void p_lower(char *text) {
    int i = 0;
    for (i = 0; text[i] != '\0'; i += 1) {
        if (text[i] >= 'A' && text[i] <= 'Z') {
            text[i] = (char)(text[i] + 32);
        }
    }
}
