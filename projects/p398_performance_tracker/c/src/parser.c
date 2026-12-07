#include "app.h"

int split_tokens(char *line, char **tokens, int max_tokens) {
    int count = 0;
    char *token = strtok(line, " \t\r\n\v\f");
    while (token != NULL && count < max_tokens) {
        tokens[count] = token;
        count += 1;
        token = strtok(NULL, " \t\r\n\v\f");
    }
    return count;
}

int parse_integer(const char *token, int *value) {
    if (token == NULL || token[0] == '\0') {
        return 0;
    }
    int index = 0;
    int negative = 0;
    if (token[0] == '+' || token[0] == '-') {
        negative = token[0] == '-';
        index = 1;
    }
    if (token[index] == '\0') {
        return 0;
    }
    long long result = 0;
    while (token[index] != '\0') {
        char ch = token[index];
        if (ch < '0' || ch > '9') {
            return 0;
        }
        int digit = ch - '0';
        if (result > (2147483648LL - digit) / 10) {
            return 0;
        }
        result = result * 10 + digit;
        index += 1;
    }
    if (negative) {
        result = -result;
    }
    if (result < -2147483648LL || result > 2147483647LL) {
        return 0;
    }
    *value = (int)result;
    return 1;
}

int parse_bounded(const char *token, int low, int high, int *value) {
    int parsed = 0;
    if (!parse_integer(token, &parsed)) {
        return 0;
    }
    if (parsed < low || parsed > high) {
        return 0;
    }
    *value = parsed;
    return 1;
}

int parse_metric_token(const char *token, int *metric, int allow_total) {
    if (strcmp(token, "speed") == 0) {
        *metric = SPEED;
        return 1;
    }
    if (strcmp(token, "agility") == 0) {
        *metric = AGILITY;
        return 1;
    }
    if (strcmp(token, "accuracy") == 0) {
        *metric = ACCURACY;
        return 1;
    }
    if (allow_total && strcmp(token, "total") == 0) {
        *metric = TOTAL;
        return 1;
    }
    return 0;
}

const char *metric_name(int metric) {
    if (metric == SPEED) {
        return "speed";
    }
    if (metric == AGILITY) {
        return "agility";
    }
    if (metric == ACCURACY) {
        return "accuracy";
    }
    return "total";
}

int metric_limit(int metric) {
    return metric == TOTAL ? 300 : 100;
}

int valid_name(const char *name) {
    if (name == NULL) {
        return 0;
    }
    size_t length = strlen(name);
    if (length == 0 || length > NAME_LIMIT) {
        return 0;
    }
    size_t index = 0;
    while (index < length) {
        char ch = name[index];
        int letter = (ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z');
        int digit = ch >= '0' && ch <= '9';
        if (!letter && !digit && ch != '_' && ch != '-') {
            return 0;
        }
        index += 1;
    }
    return 1;
}
