#include "app.h"
#include <stdarg.h>

int tokenize(const char *line, Tokens *out) {
    int count = 0;
    int len = 0;
    char current[TOKEN_LEN];
    size_t i;
    for (i = 0; line[i] != '\0'; i += 1) {
        char ch = line[i];
        bool split = ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n'
            || ch == '\v' || ch == '\f';
        if (split) {
            if (len > 0) {
                current[len] = '\0';
                if (count < MAX_TOKENS) {
                    strcpy(out->items[count], current);
                }
                count += 1;
                len = 0;
            }
        } else if (len < TOKEN_LEN - 1) {
            current[len] = ch;
            len += 1;
        }
    }
    if (len > 0) {
        current[len] = '\0';
        if (count < MAX_TOKENS) {
            strcpy(out->items[count], current);
        }
        count += 1;
    }
    out->count = count;
    return count;
}

ParseResult parse_int(const char *text, int low, int high) {
    ParseResult result;
    size_t start = 0;
    size_t i;
    long long acc = 0;
    bool overflow = false;
    result.ok = false;
    result.value = 0;
    if (text[0] == '\0') {
        return result;
    }
    if (text[0] == '+' || text[0] == '-') {
        start = 1;
    }
    if (text[start] == '\0') {
        return result;
    }
    for (i = start; text[i] != '\0'; i += 1) {
        if (text[i] < '0' || text[i] > '9') {
            return result;
        }
    }
    for (i = start; text[i] != '\0'; i += 1) {
        acc = acc * 10 + (text[i] - '0');
        if (acc > 1000000000LL) {
            overflow = true;
            break;
        }
    }
    if (overflow) {
        return result;
    }
    if (text[0] == '-') {
        acc = -acc;
    }
    if (acc < low || acc > high) {
        return result;
    }
    result.ok = true;
    result.value = (int)acc;
    return result;
}

ParseResult parse_id(const char *text) {
    return parse_int(text, 1, 99999);
}

WordResult parse_team(const char *text) {
    WordResult result;
    upper_word(result.value, sizeof(result.value), text);
    result.ok = strcmp(result.value, "RED") == 0 || strcmp(result.value, "BLUE") == 0;
    return result;
}

WordResult parse_mode(const char *text) {
    WordResult result;
    upper_word(result.value, sizeof(result.value), text);
    result.ok = strcmp(result.value, "TDM") == 0 || strcmp(result.value, "CTF") == 0;
    return result;
}

void upper_word(char *out, size_t size, const char *in) {
    size_t i = 0;
    while (in[i] != '\0' && i + 1 < size) {
        char ch = in[i];
        if (ch >= 'a' && ch <= 'z') {
            ch = (char)(ch - 32);
        }
        out[i] = ch;
        i += 1;
    }
    out[i] = '\0';
}

void fmt_line(char *out, const char *fmt, ...) {
    va_list args;
    va_start(args, fmt);
    vsnprintf(out, LINE_LEN, fmt, args);
    va_end(args);
}
