#include "app.h"

char *trim_in_place(char *text) {
    while (*text == ' ' || *text == '\t' || *text == '\r' || *text == '\n') {
        ++text;
    }
    size_t length = strlen(text);
    while (length > 0) {
        char ch = text[length - 1];
        if (ch != ' ' && ch != '\t' && ch != '\r' && ch != '\n') {
            break;
        }
        text[length - 1] = '\0';
        --length;
    }
    return text;
}

bool tokenize_line(const char *line, TokenList *tokens) {
    char buffer[TOKEN_LEN];
    int length = 0;
    bool in_quote = false;
    bool escaped = false;
    tokens->count = 0;
    for (const char *cursor = line; *cursor != '\0'; ++cursor) {
        char ch = *cursor;
        if (escaped) {
            if (length < TOKEN_LEN - 1) {
                buffer[length++] = ch;
            }
            escaped = false;
        } else if (in_quote && ch == '\\') {
            escaped = true;
        } else if (ch == '"') {
            in_quote = !in_quote;
        } else if (!in_quote && (ch == ' ' || ch == '\t' || ch == '\r')) {
            if (length > 0) {
                if (tokens->count >= TOKEN_MAX) {
                    return false;
                }
                buffer[length] = '\0';
                strcpy(tokens->values[tokens->count], buffer);
                tokens->count += 1;
                length = 0;
            }
        } else if (length < TOKEN_LEN - 1) {
            buffer[length++] = ch;
        }
    }
    if (escaped || in_quote) {
        return false;
    }
    if (length > 0) {
        if (tokens->count >= TOKEN_MAX) {
            return false;
        }
        buffer[length] = '\0';
        strcpy(tokens->values[tokens->count], buffer);
        tokens->count += 1;
    }
    return true;
}

bool is_ascii_digits(const char *text) {
    if (*text == '\0') {
        return false;
    }
    for (const char *cursor = text; *cursor != '\0'; ++cursor) {
        if (*cursor < '0' || *cursor > '9') {
            return false;
        }
    }
    return true;
}

bool parse_integer(const char *text, int *value) {
    if (*text == '\0') {
        return false;
    }
    int sign = 1;
    const char *body = text;
    if (*body == '+' || *body == '-') {
        if (*body == '-') {
            sign = -1;
        }
        ++body;
    }
    if (!is_ascii_digits(body)) {
        return false;
    }
    long long number = 0;
    for (const char *cursor = body; *cursor != '\0'; ++cursor) {
        number = number * 10 + (*cursor - '0');
        if (number > 2147483647LL) {
            return false;
        }
    }
    *value = (int)(sign * number);
    return true;
}

bool text_field(const char *text, int limit, char *dest) {
    const char *start = text;
    while (*start == ' ' || *start == '\t' || *start == '\r' || *start == '\n') {
        ++start;
    }
    size_t length = strlen(start);
    while (length > 0) {
        char ch = start[length - 1];
        if (ch != ' ' && ch != '\t' && ch != '\r' && ch != '\n') {
            break;
        }
        --length;
    }
    if (length == 0 || (int)length > limit) {
        return false;
    }
    memcpy(dest, start, length);
    dest[length] = '\0';
    return true;
}
