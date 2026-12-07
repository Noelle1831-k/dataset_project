#include "app.h"

int tokenize_line(const char *line, TokenList *out) {
    int pos = 0;
    int count = 0;
    out->count = 0;
    while (line[pos] != '\0') {
        while (line[pos] != '\0' && isspace((unsigned char)line[pos])) {
            pos += 1;
        }
        if (line[pos] == '\0') {
            break;
        }
        int start = pos;
        while (line[pos] != '\0' && !isspace((unsigned char)line[pos])) {
            pos += 1;
        }
        int length = pos - start;
        if (count < MAX_TOKENS) {
            int copy = length;
            if (copy >= TOKEN_LEN) {
                copy = TOKEN_LEN - 1;
            }
            for (int i = 0; i < copy; i += 1) {
                out->items[count][i] = line[start + i];
            }
            out->items[count][copy] = '\0';
        }
        count += 1;
    }
    out->count = count;
    return count > 0;
}

void command_name(const TokenList *tokens, char *out, int cap) {
    out[0] = '\0';
    if (tokens->count == 0 || cap <= 1) {
        return;
    }
    int i = 0;
    while (tokens->items[0][i] != '\0' && i < cap - 1) {
        char ch = tokens->items[0][i];
        if (ch >= 'a' && ch <= 'z') {
            ch = (char)(ch - 'a' + 'A');
        }
        out[i] = ch;
        i += 1;
    }
    out[i] = '\0';
}

int is_id_char(char ch) {
    if (ch >= 'a' && ch <= 'z') {
        return 1;
    }
    if (ch >= 'A' && ch <= 'Z') {
        return 1;
    }
    if (ch >= '0' && ch <= '9') {
        return 1;
    }
    return ch == '_';
}

int is_valid_id(const char *text) {
    if (text == NULL) {
        return 0;
    }
    size_t length = strlen(text);
    if (length == 0 || length > ID_MAX_LEN) {
        return 0;
    }
    for (size_t i = 0; i < length; i += 1) {
        if (!is_id_char(text[i])) {
            return 0;
        }
    }
    return 1;
}

int parse_int_strict(const char *text, long long *out) {
    if (text == NULL) {
        return 0;
    }
    int pos = 0;
    long long sign = 1;
    if (text[0] == '\0') {
        return 0;
    }
    if (text[0] == '-' || text[0] == '+') {
        if (text[0] == '-') {
            sign = -1;
        }
        pos = 1;
    }
    if (text[pos] == '\0') {
        return 0;
    }
    long long value = 0;
    while (text[pos] != '\0') {
        char ch = text[pos];
        if (ch < '0' || ch > '9') {
            return 0;
        }
        value = value * 10 + (long long)(ch - '0');
        if (value > INT_LIMIT) {
            return 0;
        }
        pos += 1;
    }
    *out = sign * value;
    return 1;
}

int in_range(long long value, long long low, long long high) {
    return value >= low && value <= high;
}

const char *parse_int_arg(const TokenList *tokens, int index, long long low,
                          long long high, long long *out) {
    if (index >= tokens->count) {
        return "ERR ARGS";
    }
    long long value = 0;
    if (!parse_int_strict(tokens->items[index], &value)) {
        return "ERR ARGS";
    }
    if (!in_range(value, low, high)) {
        return "ERR RANGE";
    }
    *out = value;
    return NULL;
}

const char *parse_id_arg(const TokenList *tokens, int index, char *out) {
    if (index >= tokens->count) {
        return "ERR ARGS";
    }
    const char *raw = tokens->items[index];
    if (!is_valid_id(raw)) {
        return "ERR ARGS";
    }
    strcpy(out, raw);
    return NULL;
}
