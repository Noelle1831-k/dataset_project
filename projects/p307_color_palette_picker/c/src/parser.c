#include "app.h"

static const char *ID_CHARS = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_";

static int is_space_char(char ch)
{
    if (ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n') {
        return 1;
    }
    if (ch == '\v' || ch == '\f') {
        return 1;
    }
    return 0;
}

static int digit_value(char ch)
{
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

int split_tokens(char *text, char *tokens[], int max_tokens)
{
    int count = 0;
    char *cursor = text;
    while (*cursor != '\0' && count < max_tokens) {
        while (*cursor != '\0' && is_space_char(*cursor)) {
            cursor += 1;
        }
        if (*cursor == '\0') {
            break;
        }
        tokens[count] = cursor;
        count += 1;
        while (*cursor != '\0' && !is_space_char(*cursor)) {
            cursor += 1;
        }
        if (*cursor != '\0') {
            *cursor = '\0';
            cursor += 1;
        }
    }
    return count;
}

int is_identifier(const char *token)
{
    size_t length = strlen(token);
    if (length == 0 || length > 16) {
        return 0;
    }
    for (size_t i = 0; i < length; i += 1) {
        if (strchr(ID_CHARS, token[i]) == NULL) {
            return 0;
        }
    }
    return 1;
}

int parse_int(const char *token, int low, int high, int *value)
{
    size_t length = strlen(token);
    if (length == 0) {
        return 0;
    }
    size_t start = 0;
    int sign = 1;
    if (token[0] == '+' || token[0] == '-') {
        if (token[0] == '-') {
            sign = -1;
        }
        start = 1;
    }
    if (start >= length) {
        return 0;
    }
    long long acc = 0;
    for (size_t i = start; i < length; i += 1) {
        char ch = token[i];
        if (ch < '0' || ch > '9') {
            return 0;
        }
        acc = acc * 10 + (ch - '0');
        if (acc > 2147483647LL) {
            return 0;
        }
    }
    long long signed_value = acc * (long long)sign;
    if (signed_value < (long long)low || signed_value > (long long)high) {
        return 0;
    }
    *value = (int)signed_value;
    return 1;
}

int parse_hex(const char *token, Color *color)
{
    const char *body = token;
    if (token[0] == '#') {
        body = token + 1;
    }
    if (strlen(body) != 6) {
        return 0;
    }
    for (size_t i = 0; i < 6; i += 1) {
        if (digit_value(body[i]) < 0) {
            return 0;
        }
    }
    color->r = digit_value(body[0]) * 16 + digit_value(body[1]);
    color->g = digit_value(body[2]) * 16 + digit_value(body[3]);
    color->b = digit_value(body[4]) * 16 + digit_value(body[5]);
    return 1;
}

static int clamp_channel(int value)
{
    if (value < 0) {
        return 0;
    }
    if (value > 255) {
        return 255;
    }
    return value;
}

void format_hex(const Color *color, char *buffer)
{
    static const char *digits = "0123456789abcdef";
    int r = clamp_channel(color->r);
    int g = clamp_channel(color->g);
    int b = clamp_channel(color->b);
    buffer[0] = '#';
    buffer[1] = digits[r >> 4];
    buffer[2] = digits[r & 15];
    buffer[3] = digits[g >> 4];
    buffer[4] = digits[g & 15];
    buffer[5] = digits[b >> 4];
    buffer[6] = digits[b & 15];
    buffer[7] = '\0';
}

int trunc_div(int num, int den)
{
    int magnitude;
    if (den <= 0) {
        return 0;
    }
    magnitude = abs(num) / den;
    return num >= 0 ? magnitude : -magnitude;
}

int ci_equal(const char *left, const char *right)
{
    size_t i = 0;
    while (left[i] != '\0' && right[i] != '\0') {
        char a = left[i];
        char b = right[i];
        if (a >= 'A' && a <= 'Z') {
            a = (char)(a - 'A' + 'a');
        }
        if (b >= 'A' && b <= 'Z') {
            b = (char)(b - 'A' + 'a');
        }
        if (a != b) {
            return 0;
        }
        i += 1;
    }
    return left[i] == '\0' && right[i] == '\0';
}

void lower_copy(const char *source, char *target, int size)
{
    int i = 0;
    while (source[i] != '\0' && i < size - 1) {
        char ch = source[i];
        if (ch >= 'A' && ch <= 'Z') {
            ch = (char)(ch - 'A' + 'a');
        }
        target[i] = ch;
        i += 1;
    }
    target[i] = '\0';
}
