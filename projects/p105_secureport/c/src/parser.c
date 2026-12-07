#include "app.h"

void response_init(Response *response) {
    response->count = 0;
}

void response_push(Response *response, const char *line) {
    if (response->count >= SP_MAX_OUTPUT) {
        return;
    }
    snprintf(response->lines[response->count], SP_MAX_LINE, "%s", line);
    response->count += 1;
}

void upper_copy(const char *text, char *out, size_t size) {
    size_t index = 0;
    while (text[index] != '\0' && index + 1 < size) {
        char ch = text[index];
        if (ch >= 'a' && ch <= 'z') {
            out[index] = (char)(ch - 'a' + 'A');
        } else {
            out[index] = ch;
        }
        index += 1;
    }
    out[index] = '\0';
}

int tokenize(char *line, char *tokens[], int max_tokens) {
    int count = 0;
    char *scan = line;
    while (*scan != '\0') {
        while (*scan != '\0' && isspace((unsigned char)*scan)) {
            scan += 1;
        }
        if (*scan == '\0') {
            break;
        }
        if (count >= max_tokens) {
            break;
        }
        tokens[count] = scan;
        count += 1;
        while (*scan != '\0' && !isspace((unsigned char)*scan)) {
            scan += 1;
        }
        if (*scan != '\0') {
            *scan = '\0';
            scan += 1;
        }
    }
    return count;
}

bool is_digit_char(char ch) {
    return ch >= '0' && ch <= '9';
}

bool is_alnum_char(char ch) {
    if (is_digit_char(ch)) {
        return true;
    }
    if (ch >= 'a' && ch <= 'z') {
        return true;
    }
    return ch >= 'A' && ch <= 'Z';
}

bool parse_int(const char *text, long long *out) {
    size_t index = 0;
    bool negative = false;
    if (text[index] == '+' || text[index] == '-') {
        negative = text[index] == '-';
        index += 1;
    }
    if (text[index] == '\0') {
        return false;
    }
    unsigned long long value = 0;
    bool overflow = false;
    while (text[index] != '\0') {
        char ch = text[index];
        if (!is_digit_char(ch)) {
            return false;
        }
        unsigned long long digit = (unsigned long long)(ch - '0');
        if (!overflow) {
            if (value > (ULLONG_MAX - digit) / 10ULL) {
                overflow = true;
            } else {
                value = value * 10ULL + digit;
                if (value > (unsigned long long)LLONG_MAX) {
                    overflow = true;
                }
            }
        }
        index += 1;
    }
    if (overflow) {
        *out = negative ? LLONG_MIN : LLONG_MAX;
    } else if (negative) {
        *out = -(long long)value;
    } else {
        *out = (long long)value;
    }
    return true;
}

bool valid_id(const char *text) {
    size_t length = strlen(text);
    if (length == 0 || length > 16) {
        return false;
    }
    if (!is_alnum_char(text[0])) {
        return false;
    }
    size_t index = 1;
    while (text[index] != '\0') {
        char ch = text[index];
        if (!is_alnum_char(ch) && ch != '-') {
            return false;
        }
        index += 1;
    }
    return true;
}

bool valid_proto(const char *text) {
    return strcmp(text, "TCP") == 0 || strcmp(text, "UDP") == 0;
}

bool valid_action(const char *text) {
    return strcmp(text, "ALLOW") == 0 || strcmp(text, "BLOCK") == 0;
}

bool valid_verdict(const char *text) {
    return strcmp(text, "OK") == 0 || strcmp(text, "DENY") == 0;
}

bool is_field(const char *text) {
    return strcmp(text, "score") == 0 || strcmp(text, "action") == 0 ||
           strcmp(text, "proto") == 0;
}

bool in_bounds(long long value, long long low, long long high) {
    return value >= low && value <= high;
}

bool port_in_range(long long value) {
    return in_bounds(value, SP_PORT_MIN, SP_PORT_MAX);
}

bool score_in_range(long long value) {
    return in_bounds(value, 0, SP_MAX_SCORE);
}

bool bytes_in_range(long long value) {
    return in_bounds(value, 0, SP_MAX_BYTES);
}
