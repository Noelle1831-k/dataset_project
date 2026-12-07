#include "common.h"

int lex_tokenize(const char *line, char tokens[][MAX_TOKEN_LEN], int max_tokens) {
    int count = 0;
    int length = 0;
    char current[MAX_TOKEN_LEN];
    size_t i = 0;
    while (line[i] != '\0') {
        unsigned char ch = (unsigned char)line[i];
        if (isspace(ch)) {
            if (length > 0) {
                current[length] = '\0';
                if (count < max_tokens) {
                    snprintf(tokens[count], MAX_TOKEN_LEN, "%s", current);
                    count += 1;
                }
                length = 0;
            }
        } else if (length < MAX_TOKEN_LEN - 1) {
            current[length] = line[i];
            length += 1;
        }
        i += 1;
    }
    if (length > 0 && count < max_tokens) {
        current[length] = '\0';
        snprintf(tokens[count], MAX_TOKEN_LEN, "%s", current);
        count += 1;
    }
    return count;
}

bool lex_is_decimal(const char *token) {
    size_t length;
    size_t i;
    if (token == NULL || token[0] == '\0') {
        return false;
    }
    length = strlen(token);
    for (i = 0; i < length; i += 1) {
        if (token[i] < '0' || token[i] > '9') {
            return false;
        }
    }
    if (length > 1 && token[0] == '0') {
        return false;
    }
    return true;
}

bool lex_decode_int(const char *token, int64_t *out) {
    size_t length;
    size_t i;
    int64_t value = 0;
    if (!lex_is_decimal(token)) {
        return false;
    }
    length = strlen(token);
    if (length > 12) {
        return false;
    }
    for (i = 0; i < length; i += 1) {
        value = value * 10 + (int64_t)(token[i] - '0');
    }
    *out = value;
    return true;
}

bool lex_in_range(int64_t value, int64_t low, int64_t high) {
    return value >= low && value <= high;
}

bool lex_decode_id(const char *token, char *out) {
    size_t length;
    size_t i;
    if (token == NULL) {
        return false;
    }
    length = strlen(token);
    if (length < 1 || length > ID_MAX_LEN) {
        return false;
    }
    if (token[0] < 'a' || token[0] > 'z') {
        return false;
    }
    for (i = 1; i < length; i += 1) {
        char ch = token[i];
        bool lower = ch >= 'a' && ch <= 'z';
        bool digit = ch >= '0' && ch <= '9';
        if (!lower && !digit && ch != '_') {
            return false;
        }
    }
    snprintf(out, ID_MAX_LEN + 1, "%s", token);
    return true;
}

bool lex_decode_tag(const char *token, char *out) {
    size_t length;
    size_t i;
    if (token == NULL) {
        return false;
    }
    length = strlen(token);
    if (length < 1 || length > TAG_MAX_LEN) {
        return false;
    }
    for (i = 0; i < length; i += 1) {
        if (token[i] < 'a' || token[i] > 'z') {
            return false;
        }
    }
    snprintf(out, TAG_MAX_LEN + 1, "%s", token);
    return true;
}

int lex_decode_command(const char *token, char *out) {
    static const char *const known[] = {"REGISTER", "REMOVE", "GRID",  "LAYER",
                                        "FILTER",   "RENDER", "ROLLBACK", "EXIT",
                                        "QUIT"};
    size_t i;
    size_t length;
    if (token == NULL) {
        return 0;
    }
    length = strlen(token);
    if (length > MAX_TOKEN_LEN - 1) {
        length = MAX_TOKEN_LEN - 1;
    }
    for (i = 0; i < length; i += 1) {
        out[i] = (char)toupper((unsigned char)token[i]);
    }
    out[length] = '\0';
    for (i = 0; i < sizeof(known) / sizeof(known[0]); i += 1) {
        if (strcmp(out, known[i]) == 0) {
            return 1;
        }
    }
    return 0;
}
