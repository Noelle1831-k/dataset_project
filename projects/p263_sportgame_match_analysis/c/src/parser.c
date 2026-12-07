#include "app.h"

const char *parse_integer(const char *text, int *value) {
    if (text == NULL || text[0] == '\0') {
        return "ARG";
    }
    size_t start = 0;
    bool negative = false;
    if (text[0] == '+' || text[0] == '-') {
        negative = text[0] == '-';
        start = 1;
    }
    if (text[start] == '\0') {
        return "ARG";
    }
    long long magnitude = 0;
    for (size_t index = start; text[index] != '\0'; ++index) {
        char ch = text[index];
        if (ch < '0' || ch > '9') {
            return "ARG";
        }
        magnitude = magnitude * 10 + (long long)(ch - '0');
        if (magnitude > 2147483648LL) {
            return "RANGE";
        }
    }
    long long signed_value = negative ? -magnitude : magnitude;
    if (signed_value < -2147483648LL || signed_value > 2147483647LL) {
        return "RANGE";
    }
    *value = (int)signed_value;
    return NULL;
}

const char *parse_required(const char *text, int low, int high, int *value) {
    int parsed = 0;
    const char *error = parse_integer(text, &parsed);
    if (error != NULL) {
        return error;
    }
    if (parsed < low || parsed > high) {
        return "RANGE";
    }
    *value = parsed;
    return NULL;
}

const char *parse_token(const char *text, size_t limit, char *out) {
    if (text == NULL || text[0] == '\0') {
        return "ARG";
    }
    size_t length = strlen(text);
    if (length > limit) {
        return "ARG";
    }
    for (size_t index = 0; index < length; ++index) {
        char ch = text[index];
        bool letter = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z');
        bool digit = ch >= '0' && ch <= '9';
        if (!letter && !digit && ch != '_' && ch != '-') {
            return "ARG";
        }
    }
    memcpy(out, text, length + 1);
    return NULL;
}

const char *parse_sport(const char *text, char *out) {
    if (text == NULL || text[0] == '\0') {
        return "ARG";
    }
    size_t length = strlen(text);
    if (length > 16) {
        return "ARG";
    }
    for (size_t index = 0; index < length; ++index) {
        if (text[index] < 'a' || text[index] > 'z') {
            return "ARG";
        }
    }
    memcpy(out, text, length + 1);
    return NULL;
}

const char *parse_add(char *args[], size_t count, AddFields *out) {
    if (count != 7) {
        return "SYNTAX";
    }
    const char *error = parse_token(args[0], 24, out->id);
    if (error != NULL) {
        return error;
    }
    error = parse_sport(args[1], out->sport);
    if (error != NULL) {
        return error;
    }
    error = parse_token(args[2], 32, out->player);
    if (error != NULL) {
        return error;
    }
    error = parse_required(args[3], 0, 99, &out->goals);
    if (error != NULL) {
        return error;
    }
    error = parse_required(args[4], 0, 99, &out->assists);
    if (error != NULL) {
        return error;
    }
    error = parse_required(args[5], 0, 240, &out->minutes);
    if (error != NULL) {
        return error;
    }
    return parse_required(args[6], 0, 100, &out->rating);
}

const char *parse_update(char *args[], size_t count, UpdateFields *out) {
    if (count != 5) {
        return "SYNTAX";
    }
    const char *error = parse_token(args[0], 24, out->id);
    if (error != NULL) {
        return error;
    }
    error = parse_required(args[1], 0, 99, &out->goals);
    if (error != NULL) {
        return error;
    }
    error = parse_required(args[2], 0, 99, &out->assists);
    if (error != NULL) {
        return error;
    }
    error = parse_required(args[3], 0, 240, &out->minutes);
    if (error != NULL) {
        return error;
    }
    return parse_required(args[4], 0, 100, &out->rating);
}

const char *parse_id(char *args[], size_t count, char *out) {
    if (count != 1) {
        return "SYNTAX";
    }
    return parse_token(args[0], 24, out);
}

const char *parse_list(char *args[], size_t count, ListOptions *out) {
    if (count > 2) {
        return "SYNTAX";
    }
    if (count >= 1) {
        out->has_sport = true;
        const char *error = parse_sport(args[0], out->sport);
        if (error != NULL) {
            return error;
        }
    }
    if (count == 2) {
        out->has_minimum = true;
        return parse_required(args[1], 0, 100, &out->minimum);
    }
    return NULL;
}

const char *parse_top(char *args[], size_t count, TopOptions *out) {
    if (count < 1 || count > 2) {
        return "SYNTAX";
    }
    const char *error = parse_required(args[0], 1, 1000, &out->limit);
    if (error != NULL) {
        return error;
    }
    if (count == 2) {
        out->has_sport = true;
        return parse_sport(args[1], out->sport);
    }
    return NULL;
}

const char *parse_stats(char *args[], size_t count, StatsOptions *out) {
    if (count > 1) {
        return "SYNTAX";
    }
    if (count == 1) {
        out->has_sport = true;
        return parse_sport(args[0], out->sport);
    }
    return NULL;
}
