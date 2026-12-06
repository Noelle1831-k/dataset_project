#include "app.h"

int split_tokens(char *line, char **tokens, int capacity) {
    int count = 0;
    char *token = strtok(line, " \t\r\n");
    while (token != NULL && count < capacity) {
        tokens[count] = token;
        count += 1;
        token = strtok(NULL, " \t\r\n");
    }
    return count;
}

bool parse_strict_int(const char *token, long long *value) {
    if (token == NULL || token[0] == '\0') {
        return false;
    }
    size_t start = 0;
    bool negative = false;
    if (token[0] == '-' || token[0] == '+') {
        negative = token[0] == '-';
        start = 1;
        if (token[1] == '\0') {
            return false;
        }
    }
    long long parsed = 0;
    size_t index = start;
    while (token[index] != '\0') {
        char current = token[index];
        if (current < '0' || current > '9') {
            return false;
        }
        int digit = current - '0';
        if (parsed > (LLONG_MAX - digit) / 10) {
            return false;
        }
        parsed = parsed * 10 + digit;
        index += 1;
    }
    *value = negative ? -parsed : parsed;
    return true;
}

bool parse_id(const char *token, int *value) {
    long long parsed = 0;
    if (!parse_strict_int(token, &parsed) || parsed < 1 || parsed > 1000000000LL) {
        return false;
    }
    *value = (int)parsed;
    return true;
}

bool parse_score(const char *token, int *value) {
    long long parsed = 0;
    if (!parse_strict_int(token, &parsed) || parsed < -1000 || parsed > 1000) {
        return false;
    }
    *value = (int)parsed;
    return true;
}

bool parse_positive(const char *token, int *value) {
    long long parsed = 0;
    if (!parse_strict_int(token, &parsed) || parsed < 1 || parsed > 1000000LL) {
        return false;
    }
    *value = (int)parsed;
    return true;
}

bool valid_text(const char *token) {
    if (token == NULL) {
        return false;
    }
    size_t length = strlen(token);
    if (length < 1 || length > MAX_TEXT) {
        return false;
    }
    size_t index = 0;
    while (index < length) {
        char current = token[index];
        bool letter = (current >= 'A' && current <= 'Z') || (current >= 'a' && current <= 'z');
        bool digit = current >= '0' && current <= '9';
        if (!letter && !digit && current != '_' && current != '-' && current != '.') {
            return false;
        }
        index += 1;
    }
    return true;
}

void copy_text(char *destination, const char *source) {
    size_t index = 0;
    while (source[index] != '\0' && index < MAX_TEXT) {
        destination[index] = source[index];
        index += 1;
    }
    destination[index] = '\0';
}

bool parse_note_fields(char **tokens, int *id, char *title, char *tag, int *score,
                       const char **error) {
    if (!parse_id(tokens[0], id)) {
        *error = "ERR ID";
        return false;
    }
    if (!valid_text(tokens[1])) {
        *error = "ERR TITLE";
        return false;
    }
    if (!valid_text(tokens[2])) {
        *error = "ERR TAG";
        return false;
    }
    if (!parse_score(tokens[3], score)) {
        *error = "ERR SCORE";
        return false;
    }
    copy_text(title, tokens[1]);
    copy_text(tag, tokens[2]);
    return true;
}
