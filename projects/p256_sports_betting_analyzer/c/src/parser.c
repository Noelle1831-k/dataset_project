#include "app.h"

static bool is_space_char(char ch) {
    return ch == ' ' || ch == '\t' || ch == '\n' || ch == '\r' || ch == '\f' || ch == '\v';
}

static bool is_digit_char(char ch) {
    return ch >= '0' && ch <= '9';
}

int split_line(char *line, char tokens[][MAX_TOKEN], int max_tokens) {
    int count = 0;
    int index = 0;
    while (line[index] != '\0') {
        while (line[index] != '\0' && is_space_char(line[index])) {
            index += 1;
        }
        if (line[index] == '\0' || count >= max_tokens) {
            break;
        }
        int used = 0;
        while (line[index] != '\0' && !is_space_char(line[index])) {
            if (used < MAX_TOKEN - 1) {
                tokens[count][used] = line[index];
                used += 1;
            }
            index += 1;
        }
        tokens[count][used] = '\0';
        count += 1;
    }
    return count;
}

bool parse_int_token(const char *token, long long *value) {
    if (token == NULL || token[0] == '\0') {
        return false;
    }
    int index = 0;
    bool negative = false;
    if (token[0] == '+' || token[0] == '-') {
        negative = token[0] == '-';
        index = 1;
    }
    if (token[index] == '\0') {
        return false;
    }
    long long parsed = 0;
    while (token[index] != '\0') {
        if (!is_digit_char(token[index])) {
            return false;
        }
        if (parsed > 900000000000000LL) {
            return false;
        }
        parsed = parsed * 10 + (token[index] - '0');
        index += 1;
    }
    *value = negative ? -parsed : parsed;
    return true;
}

bool positive_int(const char *token, long long *value) {
    long long parsed = 0;
    if (!parse_int_token(token, &parsed) || parsed <= 0) {
        return false;
    }
    *value = parsed;
    return true;
}

bool nonnegative_int(const char *token, long long *value) {
    long long parsed = 0;
    if (!parse_int_token(token, &parsed) || parsed < 0) {
        return false;
    }
    *value = parsed;
    return true;
}

bool valid_id(const char *token) {
    if (token == NULL) {
        return false;
    }
    size_t length = strlen(token);
    if (length == 0 || length > 24) {
        return false;
    }
    for (size_t index = 0; index < length; index += 1) {
        char ch = token[index];
        bool okay = (ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z') ||
                    (ch >= '0' && ch <= '9') || ch == '_' || ch == '-';
        if (!okay) {
            return false;
        }
    }
    return true;
}

bool valid_team(const char *token) {
    if (token == NULL) {
        return false;
    }
    size_t length = strlen(token);
    if (length == 0 || length > 24) {
        return false;
    }
    for (size_t index = 0; index < length; index += 1) {
        char ch = token[index];
        bool okay = (ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z') ||
                    (ch >= '0' && ch <= '9') || ch == '_' || ch == '-' || ch == '.';
        if (!okay) {
            return false;
        }
    }
    return true;
}

bool parse_outcome(const char *token, char *value) {
    if (token == NULL || token[0] == '\0' || token[1] != '\0') {
        return false;
    }
    char ch = token[0];
    if (ch >= 'a' && ch <= 'z') {
        ch = (char)(ch - 'a' + 'A');
    }
    if (ch != 'H' && ch != 'D' && ch != 'A') {
        return false;
    }
    *value = ch;
    return true;
}

bool parse_odds(const char *token, int *value) {
    long long parsed = 0;
    if (!parse_int_token(token, &parsed) || parsed < 101 || parsed > 100000) {
        return false;
    }
    *value = (int)parsed;
    return true;
}

bool parse_form(const char *token, int *value) {
    long long parsed = 0;
    if (!parse_int_token(token, &parsed) || parsed < 0 || parsed > 100) {
        return false;
    }
    *value = (int)parsed;
    return true;
}
