#include "app.h"

static bool is_space(char ch) {
    return ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n';
}

int tokenize_line(const char *line, Tokens *out) {
    const char *p = line;
    size_t len = 0;
    out->cmd[0] = '\0';
    out->argc = 0;
    while (is_space(*p)) {
        p += 1;
    }
    if (*p == '\0') {
        return 0;
    }
    while (*p != '\0' && !is_space(*p)) {
        if (len < CMD_CAP - 1) {
            char ch = *p;
            if (ch >= 'a' && ch <= 'z') {
                ch = (char)(ch - 'a' + 'A');
            }
            out->cmd[len] = ch;
            len += 1;
        }
        p += 1;
    }
    out->cmd[len] = '\0';
    while (*p != '\0') {
        while (is_space(*p)) {
            p += 1;
        }
        if (*p == '\0') {
            break;
        }
        len = 0;
        if (out->argc < MAX_ARGS) {
            while (*p != '\0' && !is_space(*p)) {
                if (len < ARG_CAP - 1) {
                    out->args[out->argc][len] = *p;
                    len += 1;
                }
                p += 1;
            }
            out->args[out->argc][len] = '\0';
        } else {
            while (*p != '\0' && !is_space(*p)) {
                p += 1;
            }
        }
        out->argc += 1;
    }
    return 1;
}

bool valid_id(const char *token) {
    size_t len = strlen(token);
    if (len < 1 || len > ID_CAP - 1) {
        return false;
    }
    for (size_t i = 0; i < len; i += 1) {
        char ch = token[i];
        bool alpha = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z');
        bool digit = ch >= '0' && ch <= '9';
        if (!(alpha || digit || ch == '_' || ch == '-')) {
            return false;
        }
    }
    return true;
}

bool valid_kind(const char *token) {
    return strcmp(token, "process") == 0 || strcmp(token, "file") == 0 ||
           strcmp(token, "log") == 0;
}

bool valid_name(const char *token) {
    size_t len = strlen(token);
    return len >= 1 && len <= NAME_CAP - 1;
}

bool parse_int(const char *token, long *out) {
    const char *p = token;
    if (*p == '\0') {
        return false;
    }
    if (*p == '-') {
        p += 1;
    }
    if (*p == '\0') {
        return false;
    }
    const char *q = p;
    while (*q != '\0') {
        if (*q < '0' || *q > '9') {
            return false;
        }
        q += 1;
    }
    *out = strtol(token, NULL, 10);
    return true;
}

bool parse_bounded(const char *token, int low, int high, int *out) {
    long value = 0;
    if (!parse_int(token, &value)) {
        return false;
    }
    if (value < low || value > high) {
        return false;
    }
    *out = (int)value;
    return true;
}

void out_push(OutBuf *buf, const char *text) {
    if (buf->count >= OUT_MAX) {
        return;
    }
    size_t len = strlen(text);
    if (len >= OUT_CAP) {
        len = OUT_CAP - 1;
    }
    memcpy(buf->lines[buf->count], text, len);
    buf->lines[buf->count][len] = '\0';
    buf->count += 1;
}
