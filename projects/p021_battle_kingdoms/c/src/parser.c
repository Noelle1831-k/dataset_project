#include "app.h"

void parser_tokenize(const char *line, Tokens *out) {
    int index = 0;
    int count = 0;
    out->count = 0;
    while (line[index] != '\0' && count < MAX_TOKENS) {
        while (line[index] == ' ' || line[index] == '\t' || line[index] == '\r' || line[index] == '\n') {
            index += 1;
        }
        if (line[index] == '\0') {
            break;
        }
        int length = 0;
        while (line[index] != '\0' && line[index] != ' ' && line[index] != '\t' &&
               line[index] != '\r' && line[index] != '\n') {
            if (length < TOKEN_LEN - 1) {
                out->items[count][length] = line[index];
                length += 1;
            }
            index += 1;
        }
        out->items[count][length] = '\0';
        count += 1;
    }
    out->count = count;
}

int parser_parse_int(const char *text, ll *out) {
    if (text == NULL || text[0] == '\0') {
        return 0;
    }
    int index = 0;
    if (text[0] == '-') {
        index = 1;
    }
    if (text[index] == '\0') {
        return 0;
    }
    ll value = 0;
    while (text[index] != '\0') {
        char ch = text[index];
        if (ch < '0' || ch > '9') {
            return 0;
        }
        value = value * 10 + (ll)(ch - '0');
        if (value > 2147483648LL) {
            return 0;
        }
        index += 1;
    }
    if (text[0] == '-') {
        value = -value;
    }
    if (value < -2147483648LL || value > 2147483647LL) {
        return 0;
    }
    *out = value;
    return 1;
}

int parser_parse_enum(const char *text, const char *const *allowed, int n, char *out) {
    char upper[TOKEN_LEN];
    int index = 0;
    while (text[index] != '\0' && index < TOKEN_LEN - 1) {
        char ch = text[index];
        if (ch >= 'a' && ch <= 'z') {
            ch = (char)(ch - 32);
        }
        upper[index] = ch;
        index += 1;
    }
    upper[index] = '\0';
    for (int slot = 0; slot < n; slot += 1) {
        if (strcmp(upper, allowed[slot]) == 0) {
            strcpy(out, allowed[slot]);
            return 1;
        }
    }
    return 0;
}

int parser_valid_name(const char *text) {
    if (text == NULL || text[0] == '\0') {
        return 0;
    }
    int length = (int)strlen(text);
    if (length > 24) {
        return 0;
    }
    for (int index = 0; index < length; index += 1) {
        char ch = text[index];
        bool ok = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z') ||
                  (ch >= '0' && ch <= '9') || ch == '_' || ch == '-';
        if (!ok) {
            return 0;
        }
    }
    return 1;
}
