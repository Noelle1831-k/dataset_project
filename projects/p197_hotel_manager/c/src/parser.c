#include "app.h"

static bool is_space(char ch) {
    return ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n';
}

int tokenize(const char *line, Token *tokens, int maxTokens) {
    int count = 0;
    int pos = 0;
    int len = 0;
    while (line[pos] != '\0') {
        char ch = line[pos];
        if (is_space(ch)) {
            if (len > 0) {
                if (count < maxTokens) {
                    tokens[count][len] = '\0';
                    count += 1;
                }
                len = 0;
            }
            pos += 1;
            continue;
        }
        if (count < maxTokens && len < TOKEN_LEN - 1) {
            tokens[count][len] = ch;
            len += 1;
        }
        pos += 1;
    }
    if (len > 0 && count < maxTokens) {
        tokens[count][len] = '\0';
        count += 1;
    }
    return count;
}

void out_add(Out *out, const char *text) {
    if (out->count >= OUT_MAX_LINES) {
        return;
    }
    int slot = out->count;
    strncpy(out->lines[slot], text, OUT_LINE_LEN - 1);
    out->lines[slot][OUT_LINE_LEN - 1] = '\0';
    out->count += 1;
}

bool parse_uint(const char *text, long long *out) {
    int len = (int)strlen(text);
    if (len < 1 || len > 12) {
        return false;
    }
    long long value = 0;
    for (int i = 0; i < len; ++i) {
        char ch = text[i];
        if (ch < '0' || ch > '9') {
            return false;
        }
        value = value * 10 + (long long)(ch - '0');
    }
    *out = value;
    return true;
}

bool parse_range(const char *text, long long low, long long high, long long *out) {
    long long value = 0;
    if (!parse_uint(text, &value)) {
        return false;
    }
    if (value < low || value > high) {
        return false;
    }
    *out = value;
    return true;
}

bool parse_class(const char *text, char *out) {
    if (strcmp(text, "STD") != 0 && strcmp(text, "SUP") != 0 && strcmp(text, "DLX") != 0) {
        return false;
    }
    strncpy(out, text, 7);
    out[7] = '\0';
    return true;
}

bool parse_name(const char *text, char *out) {
    int len = (int)strlen(text);
    if (len < 1 || len > 24) {
        return false;
    }
    for (int i = 0; i < len; ++i) {
        char ch = text[i];
        bool digit = ch >= '0' && ch <= '9';
        bool lower = ch >= 'a' && ch <= 'z';
        bool upper = ch >= 'A' && ch <= 'Z';
        if (digit || lower || upper || ch == '_' || ch == '-') {
            continue;
        }
        return false;
    }
    strncpy(out, text, NAME_LEN - 1);
    out[NAME_LEN - 1] = '\0';
    return true;
}

void next_room_id(int roomCount, char *buf) {
    snprintf(buf, ID_LEN, "R%d", roomCount + 1);
}
