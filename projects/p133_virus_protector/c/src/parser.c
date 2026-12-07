#include "app.h"

#include <ctype.h>

static bool ascii_digit(char ch) {
    return ch >= '0' && ch <= '9';
}

static bool ascii_alnum(char ch) {
    if (ch >= 'a' && ch <= 'z') {
        return true;
    }
    if (ch >= 'A' && ch <= 'Z') {
        return true;
    }
    return ascii_digit(ch);
}

int tokenize_line(const char *line, char tokens[][MAX_TOKEN], int capacity) {
    char buffer[512];
    size_t length = strlen(line);
    if (length >= sizeof(buffer)) {
        length = sizeof(buffer) - 1;
    }
    memcpy(buffer, line, length);
    buffer[length] = '\0';
    int count = 0;
    char *token = strtok(buffer, " \t\r\n");
    while (token != NULL) {
        if (count >= capacity) {
            return capacity;
        }
        strncpy(tokens[count], token, MAX_TOKEN - 1);
        tokens[count][MAX_TOKEN - 1] = '\0';
        count += 1;
        token = strtok(NULL, " \t\r\n");
    }
    return count;
}

bool valid_id(const char *text) {
    size_t length = strlen(text);
    if (length < 1 || length > 16) {
        return false;
    }
    for (size_t i = 0; i < length; i += 1) {
        char ch = text[i];
        if (!(ascii_alnum(ch) || ch == '_' || ch == '-')) {
            return false;
        }
    }
    return true;
}

bool valid_name(const char *text) {
    size_t length = strlen(text);
    if (length < 1 || length > 24) {
        return false;
    }
    for (size_t i = 0; i < length; i += 1) {
        char ch = text[i];
        if (!(ascii_alnum(ch) || ch == '_' || ch == '-' || ch == '.' || ch == '/')) {
            return false;
        }
    }
    return true;
}

bool parse_int_strict(const char *text, long long *value) {
    size_t length = strlen(text);
    if (length == 0) {
        return false;
    }
    size_t start = 0;
    int sign = 1;
    if (text[0] == '-' || text[0] == '+') {
        start = 1;
        if (text[0] == '-') {
            sign = -1;
        }
    }
    if (start == length) {
        return false;
    }
    long long parsed = 0;
    for (size_t i = start; i < length; i += 1) {
        char ch = text[i];
        if (!ascii_digit(ch)) {
            return false;
        }
        parsed = parsed * 10 + (ch - '0');
        if (parsed > 1000000000000000LL) {
            return false;
        }
    }
    *value = parsed * sign;
    return true;
}

bool parse_severity(const char *text, int *value) {
    long long parsed = 0;
    if (!parse_int_strict(text, &parsed) || parsed < 1 || parsed > 5) {
        return false;
    }
    *value = (int)parsed;
    return true;
}

bool parse_size(const char *text, long long *value) {
    long long parsed = 0;
    if (!parse_int_strict(text, &parsed) || parsed < 0 || parsed > 1000000000LL) {
        return false;
    }
    *value = parsed;
    return true;
}

int parse_status(const char *text) {
    char upper[MAX_TOKEN];
    size_t length = strlen(text);
    if (length >= sizeof(upper)) {
        return -1;
    }
    for (size_t i = 0; i < length; i += 1) {
        upper[i] = (char)toupper((unsigned char)text[i]);
    }
    upper[length] = '\0';
    if (strcmp(upper, "ALL") == 0) {
        return STATUS_ALL;
    }
    if (strcmp(upper, "DETECTED") == 0) {
        return STATUS_DETECTED;
    }
    if (strcmp(upper, "QUARANTINED") == 0) {
        return STATUS_QUARANTINED;
    }
    if (strcmp(upper, "REMOVED") == 0) {
        return STATUS_REMOVED;
    }
    return -1;
}

bool parse_limit(const char *text, int *value) {
    long long parsed = 0;
    if (!parse_int_strict(text, &parsed) || parsed < 0 || parsed > 100) {
        return false;
    }
    *value = (int)parsed;
    return true;
}

const char *status_name(int status) {
    if (status == STATUS_DETECTED) {
        return "DETECTED";
    }
    if (status == STATUS_QUARANTINED) {
        return "QUARANTINED";
    }
    return "REMOVED";
}
