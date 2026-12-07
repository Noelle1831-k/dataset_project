#include "common.h"

static const char *ERR_TEXT[] = {
    "",
    "SYNTAX",
    "ARG",
    "RANGE",
    "SPORT",
    "JOINT",
    "DUP_ID",
    "NO_ATHLETE",
    "TICK_ORDER",
    "ROLLBACK_RANGE",
    "UNKNOWN_CMD",
    "FULL"
};

const char *lex_err_text(int code) {
    if (code < 0 || code >= (int)(sizeof(ERR_TEXT) / sizeof(ERR_TEXT[0]))) {
        return "ARG";
    }
    return ERR_TEXT[code];
}

int lex_split(const char *line, char tokens[][MAX_TOKEN], int max_tokens) {
    int count = 0;
    int index = 0;
    int stored = 0;
    bool active = false;
    const char *cursor = line;
    while (*cursor != '\0') {
        unsigned char ch = (unsigned char)*cursor;
        if (isspace(ch)) {
            if (active) {
                if (stored < max_tokens) {
                    tokens[stored][index] = '\0';
                    stored += 1;
                }
                active = false;
                index = 0;
            }
        } else {
            if (!active) {
                active = true;
                count += 1;
            }
            if (index < MAX_TOKEN - 1 && stored < max_tokens) {
                tokens[stored][index] = *cursor;
                index += 1;
            }
        }
        cursor += 1;
    }
    if (active) {
        if (stored < max_tokens) {
            tokens[stored][index] = '\0';
            stored += 1;
        }
        count += 1;
    }
    if (count > max_tokens) {
        return max_tokens + 1;
    }
    return stored;
}

int lex_parse_int(const char *text, int64_t low, int64_t high, int64_t *out) {
    if (text == NULL || text[0] == '\0') {
        return EC_ARG;
    }
    size_t pos = 0;
    bool negative = false;
    if (text[0] == '+' || text[0] == '-') {
        negative = text[0] == '-';
        pos = 1;
    }
    if (text[pos] == '\0') {
        return EC_ARG;
    }
    int64_t magnitude = 0;
    for (; text[pos] != '\0'; pos += 1) {
        char ch = text[pos];
        if (ch < '0' || ch > '9') {
            return EC_ARG;
        }
        int64_t digit = (int64_t)(ch - '0');
        if (magnitude > (INT64_MAX - digit) / 10) {
            return EC_RANGE;
        }
        magnitude = magnitude * 10 + digit;
    }
    int64_t value = negative ? -magnitude : magnitude;
    if (value < low || value > high) {
        return EC_RANGE;
    }
    *out = value;
    return EC_NONE;
}

int lex_parse_name(const char *text, size_t limit, char *out, size_t cap) {
    if (text == NULL) {
        return EC_ARG;
    }
    size_t length = strlen(text);
    if (length == 0 || length > limit || length + 1 > cap) {
        return EC_ARG;
    }
    for (size_t i = 0; i < length; i += 1) {
        char ch = text[i];
        bool digit = ch >= '0' && ch <= '9';
        bool lower = ch >= 'a' && ch <= 'z';
        bool upper = ch >= 'A' && ch <= 'Z';
        bool extra = ch == '_' || ch == '-';
        if (!digit && !lower && !upper && !extra) {
            return EC_ARG;
        }
    }
    memcpy(out, text, length + 1);
    return EC_NONE;
}

int lex_parse_word(const char *text, char *out, size_t cap) {
    if (text == NULL) {
        return EC_ARG;
    }
    size_t length = strlen(text);
    if (length == 0 || length + 1 > cap) {
        return EC_ARG;
    }
    for (size_t i = 0; i < length; i += 1) {
        char ch = text[i];
        if (!((ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z'))) {
            return EC_ARG;
        }
        out[i] = (char)toupper((unsigned char)ch);
    }
    out[length] = '\0';
    return EC_NONE;
}

int lex_parse_line(const char *line, char *command, char args[][MAX_TOKEN], int *argc) {
    char tokens[MAX_LINE_TOKENS + 2][MAX_TOKEN];
    int count = lex_split(line, tokens, MAX_LINE_TOKENS + 1);
    *argc = 0;
    command[0] = '\0';
    if (count == 0) {
        return EC_NONE;
    }
    if (count > MAX_LINE_TOKENS) {
        return EC_SYNTAX;
    }
    size_t i = 0;
    for (; tokens[0][i] != '\0'; i += 1) {
        command[i] = (char)toupper((unsigned char)tokens[0][i]);
    }
    command[i] = '\0';
    for (int k = 1; k < count; k += 1) {
        memcpy(args[k - 1], tokens[k], strlen(tokens[k]) + 1);
    }
    *argc = count - 1;
    return EC_NONE;
}
