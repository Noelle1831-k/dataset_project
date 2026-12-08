#include "common.h"

void lex_split(const char *line, LexTokens *tokens) {
    tokens->count = 0;
    const char *p = line;
    while (*p != '\0' && isspace((unsigned char)*p)) {
        ++p;
    }
    if (*p == '\0' || *p == '#') {
        return;
    }
    while (*p != '\0' && tokens->count < MAX_TOKENS) {
        const char *start = p;
        while (*p != '\0' && !isspace((unsigned char)*p)) {
            ++p;
        }
        size_t length = (size_t)(p - start);
        if (length >= TOKEN_LEN) {
            length = TOKEN_LEN - 1;
        }
        memcpy(tokens->items[tokens->count], start, length);
        tokens->items[tokens->count][length] = '\0';
        ++tokens->count;
        while (*p != '\0' && isspace((unsigned char)*p)) {
            ++p;
        }
    }
}

bool lex_decode_int(const char *token, int64_t low, int64_t high, int64_t *out) {
    const char *p = token;
    bool negative = false;
    if (*p == '+' || *p == '-') {
        negative = *p == '-';
        ++p;
    }
    if (*p == '\0') {
        return false;
    }
    int64_t value = 0;
    while (*p != '\0') {
        if (!isdigit((unsigned char)*p)) {
            return false;
        }
        if (value > 100000000000000LL) {
            return false;
        }
        value = value * 10 + (*p - '0');
        ++p;
    }
    if (negative) {
        value = -value;
    }
    if (value < low || value > high) {
        return false;
    }
    *out = value;
    return true;
}

bool lex_decode_id(const char *token, char *out, size_t size) {
    const size_t length = strlen(token);
    if (length < 1 || length > 12 || length >= size) {
        return false;
    }
    for (size_t index = 0; index < length; ++index) {
        const char ch = token[index];
        if (!((ch >= 'a' && ch <= 'z') || (ch >= '0' && ch <= '9') || ch == '_')) {
            return false;
        }
    }
    memcpy(out, token, length + 1);
    return true;
}

bool lex_decode_hex(const char *token, char *out, size_t size) {
    const char *body = token;
    if (*body == '#') {
        ++body;
    }
    if (strlen(body) != 6 || size < 8) {
        return false;
    }
    for (int index = 0; index < 6; ++index) {
        if (!isxdigit((unsigned char)body[index])) {
            return false;
        }
    }
    out[0] = '#';
    for (int index = 0; index < 6; ++index) {
        out[index + 1] = (char)toupper((unsigned char)body[index]);
    }
    out[7] = '\0';
    return true;
}

bool lex_decode_role(const char *token, char *out, size_t size) {
    char role[16];
    const size_t length = strlen(token);
    if (length >= sizeof(role) || length >= size) {
        return false;
    }
    for (size_t index = 0; index < length; ++index) {
        role[index] = (char)tolower((unsigned char)token[index]);
    }
    role[length] = '\0';
    for (int index = 0; index < 5; ++index) {
        if (strcmp(role, dom_role_name(index)) == 0) {
            memcpy(out, role, length + 1);
            return true;
        }
    }
    return false;
}

bool lex_check_arity(const char *command, int count) {
    if (strcmp(command, "DEFINE") == 0 || strcmp(command, "FILTER") == 0) {
        return count == 3;
    }
    if (strcmp(command, "UPDATE") == 0) {
        return count == 2 || count == 3;
    }
    if (strcmp(command, "REMOVE") == 0 || strcmp(command, "ROLLBACK") == 0 ||
        strcmp(command, "LEADERBOARD") == 0) {
        return count == 1;
    }
    return count == 0;
}
