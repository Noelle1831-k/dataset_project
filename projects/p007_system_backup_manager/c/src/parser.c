#include "app.h"

#include <stdarg.h>

const char *ERR_ARGS = "ERR ARGS";
const char *ERR_RANGE = "ERR RANGE";
const char *ERR_DUP = "ERR DUP";
const char *ERR_NOTFOUND = "ERR NOTFOUND";
const char *ERR_KIND = "ERR KIND";
const char *ERR_STATE = "ERR STATE";
const char *ERR_SNAP = "ERR SNAP";
const char *ERR_CMD = "ERR CMD";

void out_init(Out *out) {
    out->count = 0;
}

void out_add(Out *out, const char *fmt, ...) {
    if (out->count >= MAX_OUT_LINES) {
        return;
    }
    va_list args;
    va_start(args, fmt);
    vsnprintf(out->lines[out->count], OUT_LINE_LEN, fmt, args);
    va_end(args);
    out->count += 1;
}

void tokenize(const char *line, TokenList *tokens) {
    tokens->count = 0;
    int i = 0;
    while (line[i] != '\0') {
        while (line[i] == ' ' || line[i] == '\t' || line[i] == '\r' || line[i] == '\n') {
            i += 1;
        }
        if (line[i] == '\0') {
            break;
        }
        if (tokens->count >= MAX_TOKENS) {
            break;
        }
        int slot = tokens->count;
        int len = 0;
        while (line[i] != '\0' && line[i] != ' ' && line[i] != '\t' &&
               line[i] != '\r' && line[i] != '\n') {
            if (len < TOKEN_LEN - 1) {
                tokens->items[slot][len] = line[i];
                len += 1;
            }
            i += 1;
        }
        tokens->items[slot][len] = '\0';
        tokens->count += 1;
    }
}

char *command_of(TokenList *tokens) {
    if (tokens->count == 0) {
        return "";
    }
    char *cmd = tokens->items[0];
    for (int i = 0; cmd[i] != '\0'; i += 1) {
        if (cmd[i] >= 'a' && cmd[i] <= 'z') {
            cmd[i] = cmd[i] - 32;
        }
    }
    return cmd;
}

bool valid_int(const char *text, long long *out) {
    if (text == NULL || text[0] == '\0') {
        return false;
    }
    int start = 0;
    if (text[0] == '+') {
        start = 1;
    }
    if (text[start] == '\0') {
        return false;
    }
    long long value = 0;
    for (int i = start; text[i] != '\0'; i += 1) {
        char ch = text[i];
        if (ch < '0' || ch > '9') {
            return false;
        }
        if (value > 1000000000000000LL) {
            return false;
        }
        value = value * 10 + (long long)(ch - '0');
    }
    *out = value;
    return true;
}

bool numeric_id(const char *token, char prefix, int *out) {
    if (token == NULL || strlen(token) < 2) {
        return false;
    }
    char head = token[0];
    if (head >= 'a' && head <= 'z') {
        head = head - 32;
    }
    if (head != prefix) {
        return false;
    }
    long long value = 0;
    if (!valid_int(token + 1, &value)) {
        return false;
    }
    *out = (int)value;
    return true;
}

bool clamp_limit(long long limit, int *out) {
    if (limit < MIN_LIMIT) {
        return false;
    }
    if (limit > MAX_LIMIT) {
        *out = MAX_LIMIT;
        return true;
    }
    *out = (int)limit;
    return true;
}

bool valid_name(const char *name) {
    if (name == NULL || name[0] == '\0') {
        return false;
    }
    return (int)strlen(name) <= MAX_NAME;
}

bool in_size_range(long long size) {
    if (size < 0) {
        return false;
    }
    return size <= MAX_SIZE;
}
