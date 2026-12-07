#include "app.h"

static int is_digit_char(char ch) {
    return ch >= '0' && ch <= '9';
}

static int is_allowed_char(char ch) {
    if (ch >= 'a' && ch <= 'z') {
        return 1;
    }
    if (is_digit_char(ch)) {
        return 1;
    }
    return ch == '_' || ch == '-';
}

int split_line(const char *line, Args *args) {
    int count = 0;
    size_t index = 0;
    size_t length = strlen(line);
    while (index < length) {
        char ch = line[index];
        if (ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n') {
            index += 1;
            continue;
        }
        size_t used = 0;
        while (index < length) {
            ch = line[index];
            if (ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n') {
                break;
            }
            if (count < MAX_TOKENS && used < TOKEN_MAX - 1) {
                args->tok[count][used] = ch;
                used += 1;
            }
            index += 1;
        }
        if (count < MAX_TOKENS) {
            args->tok[count][used] = '\0';
            count += 1;
        }
    }
    args->count = count;
    return count;
}

int parse_int_strict(const char *token, long long *out) {
    if (token == NULL || token[0] == '\0') {
        return 0;
    }
    size_t start = 0;
    int negative = 0;
    if (token[0] == '+' || token[0] == '-') {
        if (token[1] == '\0') {
            return 0;
        }
        negative = token[0] == '-';
        start = 1;
    }
    long long value = 0;
    size_t i = start;
    while (token[i] != '\0') {
        char ch = token[i];
        if (!is_digit_char(ch)) {
            return 0;
        }
        int digit = ch - '0';
        if (value > (922337203685477580LL - digit) / 10) {
            return 0;
        }
        value = value * 10 + digit;
        i += 1;
    }
    *out = negative ? -value : value;
    return 1;
}

int in_range(long long value, long long low, long long high) {
    return value >= low && value <= high;
}

static int token_ok(const char *token, size_t max_len, char *out) {
    if (token == NULL) {
        return 0;
    }
    size_t length = strlen(token);
    if (length < 1 || length > max_len) {
        return 0;
    }
    size_t i = 0;
    while (i < length) {
        if (!is_allowed_char(token[i])) {
            return 0;
        }
        i += 1;
    }
    memcpy(out, token, length + 1);
    return 1;
}

int parse_id(const char *token, char *out) {
    return token_ok(token, ID_MAX, out);
}

int parse_name(const char *token, char *out) {
    return token_ok(token, NAME_MAX, out);
}

int parse_field(const char *token, char *out) {
    if (strcmp(token, "hue") == 0 || strcmp(token, "sat") == 0 ||
        strcmp(token, "bri") == 0 || strcmp(token, "name") == 0) {
        strcpy(out, token);
        return 1;
    }
    return 0;
}

void str_upper(char *text) {
    size_t i = 0;
    while (text[i] != '\0') {
        text[i] = (char)toupper((unsigned char)text[i]);
        i += 1;
    }
}

void out_init(Output *out) {
    out->count = 0;
}

void out_push(Output *out, const char *fmt, ...) {
    if (out->count >= OUT_MAX) {
        return;
    }
    va_list ap;
    va_start(ap, fmt);
    vsnprintf(out->lines[out->count], sizeof(out->lines[0]), fmt, ap);
    va_end(ap);
    out->count += 1;
}
