#include "app.h"

int split_line(const char *line, char (*tokens)[TOKEN_LEN], int max_tokens) {
    int count = 0;
    const char *cursor = line;
    while (*cursor != '\0') {
        while (*cursor == ' ' || *cursor == '\t' || *cursor == '\r' ||
               *cursor == '\n') {
            cursor += 1;
        }
        if (*cursor == '\0') {
            break;
        }
        if (count >= max_tokens) {
            break;
        }
        int length = 0;
        while (*cursor != '\0' && *cursor != ' ' && *cursor != '\t' &&
               *cursor != '\r' && *cursor != '\n') {
            if (length < TOKEN_LEN - 1) {
                tokens[count][length] = *cursor;
                length += 1;
            }
            cursor += 1;
        }
        tokens[count][length] = '\0';
        count += 1;
    }
    return count;
}

int parse_range(const char *text, long long low, long long high,
                long long *value) {
    if (text == NULL || text[0] == '\0') {
        return 0;
    }
    size_t index = 0;
    int negative = 0;
    if (text[index] == '+' || text[index] == '-') {
        negative = text[index] == '-';
        index += 1;
    }
    if (text[index] == '\0') {
        return 0;
    }
    unsigned long long accumulator = 0;
    while (text[index] != '\0') {
        char ch = text[index];
        if (ch < '0' || ch > '9') {
            return 0;
        }
        unsigned long long digit = (unsigned long long)(ch - '0');
        if (accumulator > 922337203685477580ULL) {
            return 0;
        }
        accumulator = accumulator * 10ULL + digit;
        index += 1;
    }
    if (accumulator > 9223372036854775807ULL) {
        return 0;
    }
    long long parsed = (long long)accumulator;
    if (negative) {
        parsed = -parsed;
    }
    if (parsed < low || parsed > high) {
        return 0;
    }
    *value = parsed;
    return 1;
}

int valid_city(const char *token) {
    if (token == NULL) {
        return 0;
    }
    size_t length = strlen(token);
    if (length == 0 || length > 12) {
        return 0;
    }
    for (size_t i = 0; i < length; i += 1) {
        char ch = token[i];
        int alpha = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z');
        int digit = ch >= '0' && ch <= '9';
        if (!alpha && !digit) {
            return 0;
        }
    }
    return 1;
}

int is_mode(const char *mode) {
    return strcmp(mode, "short") == 0 || strcmp(mode, "cheap") == 0 ||
           strcmp(mode, "calm") == 0;
}

int parse_route_args(char (*tokens)[TOKEN_LEN], int count, Route *route) {
    if (count != 8) {
        return 0;
    }
    long long rid = 0;
    if (!parse_range(tokens[1], 1, 999999, &rid)) {
        return 0;
    }
    if (!valid_city(tokens[2]) || !valid_city(tokens[3])) {
        return 0;
    }
    long long distance = 0;
    long long minutes = 0;
    long long cost = 0;
    long long traffic = 0;
    if (!parse_range(tokens[4], 1, 10000, &distance) ||
        !parse_range(tokens[5], 1, 100000, &minutes) ||
        !parse_range(tokens[6], 0, 10000000, &cost) ||
        !parse_range(tokens[7], 0, 100, &traffic)) {
        return 0;
    }
    route->rid = (int)rid;
    snprintf(route->origin, CITY_LEN, "%s", tokens[2]);
    snprintf(route->dest, CITY_LEN, "%s", tokens[3]);
    route->distance = distance;
    route->minutes = minutes;
    route->cost = cost;
    route->traffic = traffic;
    return 1;
}
