#include "app.h"

static bool separator(char ch) {
    return ch == ' ' || ch == '\t' || ch == '\r' ||
           ch == '\n' || ch == '\f' || ch == '\v';
}

int tokenize_line(const char *line, char tokens[][MAX_TOKEN_LEN],
                  int max_tokens) {
    int count = 0;
    const char *cursor = line;
    while (*cursor != '\0') {
        while (*cursor != '\0' && separator(*cursor)) {
            cursor++;
        }
        if (*cursor == '\0') {
            break;
        }
        int length = 0;
        while (*cursor != '\0' && !separator(*cursor)) {
            if (length < MAX_TOKEN_LEN - 1) {
                tokens[count][length] = *cursor;
                length++;
            }
            cursor++;
        }
        tokens[count][length] = '\0';
        count++;
        if (count >= max_tokens) {
            break;
        }
    }
    return count;
}

bool parse_int(const char *token, ll *value) {
    if (token == NULL || token[0] == '\0') {
        return false;
    }
    int pos = 0;
    ll sign = 1;
    if (token[0] == '+' || token[0] == '-') {
        if (token[0] == '-') {
            sign = -1;
        }
        pos = 1;
    }
    if (token[pos] == '\0') {
        return false;
    }
    ll result = 0;
    while (token[pos] != '\0') {
        char ch = token[pos];
        if (ch < '0' || ch > '9') {
            return false;
        }
        ll digit = ch - '0';
        if (result > (1000000000000000000LL - digit) / 10) {
            return false;
        }
        result = result * 10 + digit;
        pos++;
    }
    *value = sign * result;
    return true;
}

bool bounded_int(const char *token, ll low, ll high, ll *value) {
    ll parsed = 0;
    if (!parse_int(token, &parsed)) {
        return false;
    }
    if (parsed < low || parsed > high) {
        return false;
    }
    *value = parsed;
    return true;
}

bool valid_word(const char *token) {
    if (token == NULL) {
        return false;
    }
    size_t length = strlen(token);
    if (length < 1 || length > WORD_LEN) {
        return false;
    }
    size_t i = 0;
    while (i < length) {
        int code = (unsigned char)token[i];
        if (code < 33 || code > 126) {
            return false;
        }
        i++;
    }
    return true;
}

void lower_ascii(const char *source, char *target) {
    size_t i = 0;
    while (source[i] != '\0' && i < WORD_LEN) {
        char ch = source[i];
        if (ch >= 'A' && ch <= 'Z') {
            target[i] = (char)(ch + 32);
        } else {
            target[i] = ch;
        }
        i++;
    }
    target[i] = '\0';
}

void copy_word(char *target, const char *source) {
    size_t i = 0;
    while (source[i] != '\0' && i < WORD_LEN) {
        target[i] = source[i];
        i++;
    }
    target[i] = '\0';
}

void output_set(char *output, size_t capacity, const char *text) {
    if (capacity == 0) {
        return;
    }
    snprintf(output, capacity, "%s", text);
}

void output_append(char *output, size_t capacity, const char *text) {
    size_t used = strlen(output);
    if (used >= capacity - 1) {
        return;
    }
    snprintf(output + used, capacity - used, "%s", text);
}
