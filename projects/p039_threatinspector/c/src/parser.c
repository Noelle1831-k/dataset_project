#include "app.h"

#include <ctype.h>

int tokenize_line(const char *line, TokenList *out) {
    size_t pos = 0;
    out->count = 0;
    while (line[pos] != '\0' && out->count < MAX_TOKENS) {
        while (line[pos] != '\0' && isspace((unsigned char)line[pos])) {
            pos += 1;
        }
        if (line[pos] == '\0') {
            break;
        }
        size_t len = 0;
        while (line[pos] != '\0' && !isspace((unsigned char)line[pos])) {
            if (len < MAX_TOKEN - 1) {
                out->tokens[out->count][len] = line[pos];
                len += 1;
            }
            pos += 1;
        }
        out->tokens[out->count][len] = '\0';
        out->count += 1;
    }
    return out->count;
}

bool parse_int(const char *token, int low, int high, int *out) {
    size_t start = 0;
    long long sign = 1;
    if (token == NULL || token[0] == '\0') {
        return false;
    }
    if (token[0] == '+') {
        start = 1;
    } else if (token[0] == '-') {
        sign = -1;
        start = 1;
    }
    if (token[start] == '\0') {
        return false;
    }
    long long value = 0;
    for (size_t i = start; token[i] != '\0'; i += 1) {
        if (token[i] < '0' || token[i] > '9') {
            return false;
        }
        value = value * 10 + (token[i] - '0');
        if (value > 1000000000000000LL) {
            return false;
        }
    }
    long long signed_value = sign * value;
    if (signed_value < (long long)low || signed_value > (long long)high) {
        return false;
    }
    *out = (int)signed_value;
    return true;
}

bool parse_id(const char *token, char *out) {
    if (token == NULL) {
        return false;
    }
    size_t len = strlen(token);
    if (len == 0 || len > MAX_ID) {
        return false;
    }
    for (size_t i = 0; i < len; i += 1) {
        char ch = token[i];
        bool alpha = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z');
        bool digit = ch >= '0' && ch <= '9';
        bool punct = ch == '_' || ch == '.' || ch == ':' || ch == '-';
        if (!alpha && !digit && !punct) {
            return false;
        }
    }
    memcpy(out, token, len);
    out[len] = '\0';
    return true;
}

bool parse_name(const char *token, char *out) {
    if (token == NULL) {
        return false;
    }
    size_t len = strlen(token);
    if (len == 0 || len > MAX_NAME) {
        return false;
    }
    for (size_t i = 0; i < len; i += 1) {
        unsigned char code = (unsigned char)token[i];
        if (code < 33 || code > 126) {
            return false;
        }
    }
    memcpy(out, token, len);
    out[len] = '\0';
    return true;
}

bool parse_class(const char *token, char *out) {
    int weight = class_weight(token);
    if (weight <= 0) {
        return false;
    }
    strcpy(out, token);
    return true;
}

int class_weight(const char *cls) {
    if (cls == NULL) {
        return 0;
    }
    if (strcmp(cls, "clean") == 0) {
        return 10;
    }
    if (strcmp(cls, "pup") == 0) {
        return 30;
    }
    if (strcmp(cls, "suspicious") == 0) {
        return 45;
    }
    if (strcmp(cls, "malware") == 0) {
        return 80;
    }
    if (strcmp(cls, "ransomware") == 0) {
        return 95;
    }
    return 0;
}

bool parse_flags(const char *token, int *out) {
    return parse_int(token, 0, 15, out);
}

bool arity(const TokenList *tokens, int expected) {
    return tokens->count == expected;
}

bool token_equals_ci(const char *token, const char *upper) {
    size_t len = strlen(upper);
    if (strlen(token) != len) {
        return false;
    }
    for (size_t i = 0; i < len; i += 1) {
        char ch = token[i];
        if (ch >= 'a' && ch <= 'z') {
            ch = (char)(ch - 'a' + 'A');
        }
        if (ch != upper[i]) {
            return false;
        }
    }
    return true;
}

void emit_error(const char *code) {
    printf("ERR %s\n", code);
}
