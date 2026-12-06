#include "app.h"

static bool is_space_char(char ch) {
    if (ch == ' ' || ch == '\t' || ch == '\n') {
        return true;
    }
    if (ch == '\r' || ch == '\v' || ch == '\f') {
        return true;
    }
    return false;
}

static bool next_token(const char **cursor, char *buf, size_t cap) {
    const char *p = *cursor;
    while (*p != '\0' && is_space_char(*p)) {
        p += 1;
    }
    if (*p == '\0') {
        *cursor = p;
        return false;
    }
    size_t used = 0;
    while (*p != '\0' && !is_space_char(*p)) {
        if (used + 1 < cap) {
            buf[used] = *p;
            used += 1;
        }
        p += 1;
    }
    buf[used] = '\0';
    *cursor = p;
    return true;
}

bool command_parse(const char *line, Command *cmd) {
    const char *cursor = line;
    char token[MAX_TOKEN];
    cmd->argc = 0;
    cmd->verb[0] = '\0';
    if (!next_token(&cursor, token, sizeof(token))) {
        return false;
    }
    size_t used = 0;
    size_t pos = 0;
    while (token[pos] != '\0' && used + 1 < sizeof(cmd->verb)) {
        char ch = token[pos];
        if (ch >= 'a' && ch <= 'z') {
            ch = (char)(ch - 32);
        }
        cmd->verb[used] = ch;
        used += 1;
        pos += 1;
    }
    cmd->verb[used] = '\0';
    while (next_token(&cursor, token, sizeof(token))) {
        if (cmd->argc < MAX_ARGS) {
            size_t copy = strlen(token);
            if (copy >= MAX_TOKEN) {
                copy = MAX_TOKEN - 1;
            }
            memcpy(cmd->args[cmd->argc], token, copy);
            cmd->args[cmd->argc][copy] = '\0';
        }
        cmd->argc += 1;
    }
    return true;
}

bool parse_int_strict(const char *tok, long long *out) {
    if (tok == NULL || tok[0] == '\0') {
        return false;
    }
    size_t start = 0;
    if (tok[0] == '-') {
        start = 1;
        if (tok[1] == '\0') {
            return false;
        }
    }
    long long value = 0;
    size_t i = start;
    while (tok[i] != '\0') {
        char ch = tok[i];
        if (ch < '0' || ch > '9') {
            return false;
        }
        value = value * 10 + (ch - '0');
        if (value > 1000000000000LL) {
            value = 1000000000000LL;
        }
        i += 1;
    }
    if (start == 1) {
        value = -value;
    }
    *out = value;
    return true;
}

bool parse_scalar(const char *tok, long long lo, long long hi, long long *out) {
    long long value = 0;
    if (!parse_int_strict(tok, &value)) {
        return false;
    }
    if (value < lo || value > hi) {
        return false;
    }
    *out = value;
    return true;
}

bool parse_id(const char *tok, char *out, size_t cap) {
    if (tok == NULL) {
        return false;
    }
    size_t size = strlen(tok);
    if (size < 1 || size > 16) {
        return false;
    }
    for (size_t i = 0; i < size; i += 1) {
        char ch = tok[i];
        bool lower = ch >= 'a' && ch <= 'z';
        bool upper = ch >= 'A' && ch <= 'Z';
        bool digit = ch >= '0' && ch <= '9';
        if (!lower && !upper && !digit && ch != '_') {
            return false;
        }
    }
    if (size + 1 > cap) {
        return false;
    }
    memcpy(out, tok, size);
    out[size] = '\0';
    return true;
}

static int hex_digit_value(char ch) {
    if (ch >= '0' && ch <= '9') {
        return ch - '0';
    }
    if (ch >= 'a' && ch <= 'f') {
        return ch - 'a' + 10;
    }
    if (ch >= 'A' && ch <= 'F') {
        return ch - 'A' + 10;
    }
    return -1;
}

bool parse_hex_color(const char *tok, int *out) {
    if (tok == NULL) {
        return false;
    }
    const char *body = tok;
    if (body[0] == '#') {
        body += 1;
    }
    if (strlen(body) != 6) {
        return false;
    }
    int packed = 0;
    for (int i = 0; i < 6; i += 1) {
        int digit = hex_digit_value(body[i]);
        if (digit < 0) {
            return false;
        }
        packed = packed * 16 + digit;
    }
    *out = packed;
    return true;
}

void hex_text(int packed, char *out, size_t cap) {
    snprintf(out, cap, "#%02X%02X%02X", channel_of(packed, 16),
             channel_of(packed, 8), channel_of(packed, 0));
}

int channel_of(int packed, int shift) {
    return (packed >> shift) & 0xFF;
}

int pack_color(int red, int green, int blue) {
    return red * 65536 + green * 256 + blue;
}
