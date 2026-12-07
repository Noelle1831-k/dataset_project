#include "common.h"

static bool ascii_alpha(char ch) {
    return (ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z');
}

static bool ascii_digit(char ch) {
    return ch >= '0' && ch <= '9';
}

static bool id_char(char ch) {
    return ascii_alpha(ch) || ascii_digit(ch) || ch == '_' || ch == '-';
}

static bool space_char(char ch) {
    return ch == ' ' || ch == '\t' || ch == '\n' || ch == '\r' || ch == '\f' || ch == '\v';
}

int lex_tokenize(const char *raw, Token tokens[], int maximum) {
    int count = 0;
    size_t index = 0;
    while (raw[index] != '\0') {
        while (raw[index] != '\0' && space_char(raw[index])) {
            index += 1;
        }
        if (raw[index] == '\0') {
            break;
        }
        if (count >= maximum) {
            err_set("BAD_SYNTAX");
            return -1;
        }
        int length = 0;
        while (raw[index] != '\0' && !space_char(raw[index])) {
            char ch = raw[index];
            if ((unsigned char)ch < 33 || (unsigned char)ch > 126 || length >= TOKEN_CAP - 1) {
                err_set("BAD_SYNTAX");
                return -1;
            }
            tokens[count][length] = ch;
            length += 1;
            index += 1;
        }
        tokens[count][length] = '\0';
        count += 1;
    }
    return count;
}

int lex_parse_id(const char *value, char output[25]) {
    size_t length = strlen(value);
    if (length < 1 || length > 24 || !id_char(value[0]) || !(ascii_alpha(value[0]) || ascii_digit(value[0]))) {
        err_set("BAD_ID");
        return 0;
    }
    for (size_t index = 0; index < length; index += 1) {
        if (!id_char(value[index])) {
            err_set("BAD_ID");
            return 0;
        }
    }
    memcpy(output, value, length + 1);
    return 1;
}

int lex_parse_text(const char *value, char output[49], const char *code) {
    size_t length = strlen(value);
    if (length < 1 || length > 48) {
        err_set(code);
        return 0;
    }
    for (size_t index = 0; index < length; index += 1) {
        if ((unsigned char)value[index] < 33 || (unsigned char)value[index] > 126 || value[index] == '=') {
            err_set(code);
            return 0;
        }
    }
    memcpy(output, value, length + 1);
    return 1;
}

int lex_parse_int(const char *value, long long minimum, long long maximum, long long *output) {
    if (value[0] == '\0') {
        err_set("BAD_VALUE");
        return 0;
    }
    size_t index = 0;
    long long sign = 1;
    if (value[0] == '+' || value[0] == '-') {
        if (value[0] == '-') {
            sign = -1;
        }
        index = 1;
    }
    if (value[index] == '\0') {
        err_set("BAD_VALUE");
        return 0;
    }
    long long total = 0;
    for (; value[index] != '\0'; index += 1) {
        if (!ascii_digit(value[index])) {
            err_set("BAD_VALUE");
            return 0;
        }
        total = total * 10 + (long long)(value[index] - '0');
        if (total > 1000000000LL) {
            err_set("BAD_VALUE");
            return 0;
        }
    }
    long long number = sign * total;
    if (number < minimum || number > maximum) {
        err_set("BAD_VALUE");
        return 0;
    }
    *output = number;
    return 1;
}

int lex_split_pair(const char *token, char key[20], char value[64]) {
    const char *at = strchr(token, '=');
    if (at == NULL) {
        err_set("BAD_SYNTAX");
        return 0;
    }
    size_t key_len = (size_t)(at - token);
    size_t value_len = strlen(at + 1);
    if (key_len < 1 || key_len >= 20 || value_len < 1 || value_len >= 64) {
        err_set("BAD_SYNTAX");
        return 0;
    }
    if (!(token[0] >= 'a' && token[0] <= 'z')) {
        err_set("BAD_SYNTAX");
        return 0;
    }
    for (size_t index = 0; index < key_len; index += 1) {
        char ch = token[index];
        if (!(ch >= 'a' && ch <= 'z') && ch != '_') {
            err_set("BAD_SYNTAX");
            return 0;
        }
    }
    memcpy(key, token, key_len);
    key[key_len] = '\0';
    memcpy(value, at + 1, value_len + 1);
    return 1;
}
