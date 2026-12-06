#include "app.h"

static void copyToken(char *dst, int cap, const char *src) {
    int i = 0;
    while (src[i] != '\0' && i < cap - 1) {
        dst[i] = src[i];
        i += 1;
    }
    dst[i] = '\0';
}

static void copyUpper(char *dst, int cap, const char *src) {
    int i = 0;
    while (src[i] != '\0' && i < cap - 1) {
        char ch = src[i];
        if (ch >= 'a' && ch <= 'z') {
            ch = (char)(ch - 'a' + 'A');
        }
        dst[i] = ch;
        i += 1;
    }
    dst[i] = '\0';
}

int parseCmd(const char *line, Command *cmd) {
    char buf[LINE_BUF];
    size_t n = strlen(line);
    if (n >= (size_t)LINE_BUF) {
        n = (size_t)LINE_BUF - 1;
    }
    memcpy(buf, line, n);
    buf[n] = '\0';
    cmd->argc = 0;
    cmd->verb[0] = '\0';
    int first = 1;
    char *p = buf;
    while (*p != '\0') {
        while (*p != '\0' && isspace((unsigned char)*p)) {
            p += 1;
        }
        if (*p == '\0') {
            break;
        }
        char *start = p;
        while (*p != '\0' && !isspace((unsigned char)*p)) {
            p += 1;
        }
        if (*p != '\0') {
            *p = '\0';
            p += 1;
        }
        if (first) {
            copyUpper(cmd->verb, MAX_VERB_LEN, start);
            first = 0;
        } else if (cmd->argc < MAX_ARGS) {
            copyToken(cmd->args[cmd->argc], MAX_ARG_LEN, start);
            cmd->argc += 1;
        }
    }
    return first == 0;
}

int argCount(const Command *cmd, int expected) {
    return cmd->argc == expected;
}

int isInt(const char *tok) {
    int i = 0;
    if (tok == NULL || tok[0] == '\0') {
        return 0;
    }
    if (tok[0] == '+' || tok[0] == '-') {
        i = 1;
    }
    if (tok[i] == '\0') {
        return 0;
    }
    while (tok[i] != '\0') {
        if (!isdigit((unsigned char)tok[i])) {
            return 0;
        }
        i += 1;
    }
    return 1;
}

int parseInt10(const char *tok) {
    int i = 0;
    int neg = 0;
    long long value = 0;
    if (tok[0] == '+') {
        i = 1;
    } else if (tok[0] == '-') {
        neg = 1;
        i = 1;
    }
    while (tok[i] != '\0') {
        value = value * 10 + (tok[i] - '0');
        i += 1;
    }
    if (neg) {
        value = -value;
    }
    return (int)value;
}

int boundedInt(const char *tok, int lo, int hi, int *out) {
    if (!isInt(tok)) {
        return 0;
    }
    int value = parseInt10(tok);
    if (value < lo || value > hi) {
        return 0;
    }
    *out = value;
    return 1;
}

int validId(const char *tok) {
    int i = 0;
    if (tok == NULL || tok[0] == '\0') {
        return 0;
    }
    while (tok[i] != '\0') {
        if (i >= MAX_ID_LEN) {
            return 0;
        }
        char ch = tok[i];
        int digit = ch >= '0' && ch <= '9';
        int upper = ch >= 'A' && ch <= 'Z';
        int lower = ch >= 'a' && ch <= 'z';
        if (!(digit || upper || lower || ch == '_')) {
            return 0;
        }
        i += 1;
    }
    return 1;
}
