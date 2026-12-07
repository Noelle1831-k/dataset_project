#include "app.h"

int tokenize(char *line, char **tokens, int max_tokens) {
    int count = 0;
    char *cursor = line;
    while (*cursor != '\0') {
        while (*cursor == ' ' || *cursor == '\t' || *cursor == '\r' || *cursor == '\n') {
            cursor += 1;
        }
        if (*cursor == '\0') {
            break;
        }
        if (count >= max_tokens) {
            break;
        }
        tokens[count] = cursor;
        count += 1;
        while (*cursor != '\0' && *cursor != ' ' && *cursor != '\t' && *cursor != '\r' && *cursor != '\n') {
            cursor += 1;
        }
        if (*cursor != '\0') {
            *cursor = '\0';
            cursor += 1;
        }
    }
    return count;
}

bool parse_int(const char *tok, int *out) {
    if (tok == NULL || *tok == '\0') {
        return false;
    }
    const char *cursor = tok;
    int sign = 1;
    if (*cursor == '-') {
        sign = -1;
        cursor += 1;
    } else if (*cursor == '+') {
        cursor += 1;
    }
    if (*cursor == '\0') {
        return false;
    }
    long long value = 0;
    while (*cursor != '\0') {
        if (*cursor < '0' || *cursor > '9') {
            return false;
        }
        value = value * 10 + (*cursor - '0');
        if (value > INT_LIMIT) {
            return false;
        }
        cursor += 1;
    }
    *out = (int)(sign * (int)value);
    return true;
}

bool parse_name(const char *tok, char *out) {
    if (tok == NULL) {
        return false;
    }
    size_t len = strlen(tok);
    if (len == 0 || len > MAX_NAME) {
        return false;
    }
    size_t i;
    for (i = 0; i < len; i += 1) {
        char ch = tok[i];
        if (!(ch >= 'a' && ch <= 'z') && !(ch >= 'A' && ch <= 'Z') && ch != '_') {
            return false;
        }
    }
    memcpy(out, tok, len + 1);
    return true;
}

void buf_printf(char *buf, size_t cap, const char *fmt, ...) {
    size_t used = strlen(buf);
    if (used >= cap) {
        return;
    }
    va_list args;
    va_start(args, fmt);
    vsnprintf(buf + used, cap - used, fmt, args);
    va_end(args);
}
