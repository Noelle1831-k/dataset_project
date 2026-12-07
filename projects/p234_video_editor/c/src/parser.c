#include "app.h"

#include <ctype.h>
#include <limits.h>

int split_line(char *line, char **tokens, int limit) {
    int count = 0;
    char *token = strtok(line, " \t\r\n");
    while (token != NULL) {
        if (count >= limit) {
            return limit;
        }
        tokens[count] = token;
        count += 1;
        token = strtok(NULL, " \t\r\n");
    }
    return count;
}

bool parse_ll(const char *text, long long *value) {
    if (text == NULL || text[0] == '\0') {
        return false;
    }
    size_t index = 0;
    int sign = 1;
    if (text[0] == '+' || text[0] == '-') {
        sign = text[0] == '-' ? -1 : 1;
        index = 1;
    }
    if (text[index] == '\0') {
        return false;
    }
    long long parsed = 0;
    while (text[index] != '\0') {
        if (!isdigit((unsigned char)text[index])) {
            return false;
        }
        int digit = text[index] - '0';
        if (parsed > (LLONG_MAX - digit) / 10) {
            return false;
        }
        parsed = parsed * 10 + digit;
        index += 1;
    }
    *value = sign < 0 ? -parsed : parsed;
    return true;
}

bool parse_bounded(const char *text, long long low, long long high, long long *value) {
    long long parsed = 0;
    if (!parse_ll(text, &parsed) || parsed < low || parsed > high) {
        return false;
    }
    *value = parsed;
    return true;
}

bool valid_id(const char *text) {
    size_t length = strlen(text);
    if (length == 0 || length > MAX_ID) {
        return false;
    }
    for (size_t index = 0; index < length; index += 1) {
        if (!isalnum((unsigned char)text[index]) && text[index] != '_') {
            return false;
        }
    }
    return true;
}

bool valid_kind(const char *text) {
    return strcmp(text, "V") == 0 || strcmp(text, "A") == 0;
}

bool valid_filter(const char *text) {
    return strcmp(text, "none") == 0 || strcmp(text, "blur") == 0 ||
           strcmp(text, "sepia") == 0 || strcmp(text, "mono") == 0 ||
           strcmp(text, "vivid") == 0;
}

long long filter_weight(const char *name) {
    if (strcmp(name, "blur") == 0) {
        return 200;
    }
    if (strcmp(name, "sepia") == 0) {
        return 400;
    }
    if (strcmp(name, "mono") == 0) {
        return 600;
    }
    if (strcmp(name, "vivid") == 0) {
        return 800;
    }
    return 0;
}

long long trunc_div(long long numerator, long long denominator) {
    if (denominator == 0) {
        return 0;
    }
    return numerator / denominator;
}
