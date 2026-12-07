#include "app.h"

static bool is_space_char(char ch) {
    if (ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n') {
        return true;
    }
    if (ch == '\v' || ch == '\f') {
        return true;
    }
    return false;
}

int split_line(char *line, char *tokens[], int max_tokens) {
    int count = 0;
    char *cursor = line;
    while (*cursor != '\0') {
        while (*cursor != '\0' && is_space_char(*cursor)) {
            cursor += 1;
        }
        if (*cursor == '\0') {
            break;
        }
        if (count >= max_tokens) {
            break;
        }
        tokens[count] = cursor;
        count += 1;
        while (*cursor != '\0' && !is_space_char(*cursor)) {
            cursor += 1;
        }
        if (*cursor != '\0') {
            *cursor = '\0';
            cursor += 1;
        }
    }
    return count;
}

bool parse_int_arg(const char *text, int *out) {
    if (text == NULL || *text == '\0') {
        return false;
    }
    size_t index = 0;
    bool negative = false;
    if (*text == '-' || *text == '+') {
        negative = *text == '-';
        index = 1;
    }
    if (text[index] == '\0') {
        return false;
    }
    long long value = 0;
    while (text[index] != '\0') {
        char ch = text[index];
        if (ch < '0' || ch > '9') {
            return false;
        }
        value = value * 10 + (long long)(ch - '0');
        if (value > 2147483648LL) {
            return false;
        }
        index += 1;
    }
    if (negative) {
        value = -value;
    }
    if (value < -2147483648LL || value > 2147483647LL) {
        return false;
    }
    *out = (int)value;
    return true;
}

bool valid_token(const char *text, size_t limit) {
    if (text == NULL) {
        return false;
    }
    size_t length = strlen(text);
    if (length == 0 || length > limit) {
        return false;
    }
    for (size_t index = 0; index < length; index += 1) {
        char ch = text[index];
        bool letter = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z');
        bool digit = ch >= '0' && ch <= '9';
        if (!letter && !digit && ch != '_') {
            return false;
        }
    }
    return true;
}

static bool ci_equal(const char *left, const char *right) {
    size_t index = 0;
    while (left[index] != '\0' && right[index] != '\0') {
        char a = left[index];
        char b = right[index];
        if (a >= 'A' && a <= 'Z') {
            a = (char)(a - 'A' + 'a');
        }
        if (b >= 'A' && b <= 'Z') {
            b = (char)(b - 'A' + 'a');
        }
        if (a != b) {
            return false;
        }
        index += 1;
    }
    return left[index] == '\0' && right[index] == '\0';
}

const char *canonical_role(const char *text) {
    if (text == NULL) {
        return NULL;
    }
    if (ci_equal(text, "tank")) {
        return "tank";
    }
    if (ci_equal(text, "healer")) {
        return "healer";
    }
    if (ci_equal(text, "dps")) {
        return "dps";
    }
    if (ci_equal(text, "support")) {
        return "support";
    }
    if (ci_equal(text, "control")) {
        return "control";
    }
    return NULL;
}

int role_bonus(const char *role) {
    if (role == NULL) {
        return 0;
    }
    if (strcmp(role, "tank") == 0) {
        return 5;
    }
    if (strcmp(role, "healer") == 0) {
        return 7;
    }
    if (strcmp(role, "dps") == 0) {
        return 3;
    }
    if (strcmp(role, "support") == 0) {
        return 4;
    }
    if (strcmp(role, "control") == 0) {
        return 6;
    }
    return 0;
}
