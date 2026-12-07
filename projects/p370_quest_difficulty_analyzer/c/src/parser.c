#include "app.h"

static int is_space_char(char ch) {
    if (ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n') {
        return 1;
    }
    return ch == '\v' || ch == '\f';
}

int split_line(const char *line, char tokens[][MAX_TOKEN], int max_tokens) {
    int count = 0;
    int length = 0;
    char current[MAX_TOKEN];
    int i = 0;
    while (line[i] != '\0') {
        char ch = line[i];
        if (is_space_char(ch)) {
            if (length > 0) {
                current[length] = '\0';
                if (count < max_tokens) {
                    strncpy(tokens[count], current, MAX_TOKEN - 1);
                    tokens[count][MAX_TOKEN - 1] = '\0';
                    count += 1;
                }
                length = 0;
            }
        } else if (length < MAX_TOKEN - 1) {
            current[length] = ch;
            length += 1;
        }
        i += 1;
    }
    if (length > 0 && count < max_tokens) {
        current[length] = '\0';
        strncpy(tokens[count], current, MAX_TOKEN - 1);
        tokens[count][MAX_TOKEN - 1] = '\0';
        count += 1;
    }
    return count;
}

int parse_uint(const char *token, long long *out) {
    if (token == NULL || token[0] == '\0') {
        return 0;
    }
    long long value = 0;
    int i = 0;
    while (token[i] != '\0') {
        char ch = token[i];
        if (ch < '0' || ch > '9') {
            return 0;
        }
        int digit = ch - '0';
        if (value > 1000000000LL) {
            return 0;
        }
        value = value * 10 + digit;
        if (value > 1000000000LL) {
            return 0;
        }
        i += 1;
    }
    *out = value;
    return 1;
}

int valid_id(const char *token) {
    if (token == NULL) {
        return 0;
    }
    size_t length = strlen(token);
    if (length == 0 || length > 32) {
        return 0;
    }
    size_t i = 0;
    while (i < length) {
        char ch = token[i];
        if ((ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z') || (ch >= '0' && ch <= '9')) {
            i += 1;
            continue;
        }
        if (ch == '_' || ch == '-') {
            i += 1;
            continue;
        }
        return 0;
    }
    return 1;
}

int in_range_ll(long long value, long long low, long long high) {
    return value >= low && value <= high;
}

int parse_quest_params(char tokens[][MAX_TOKEN], int count, QuestParams *out) {
    if (count != 3) {
        return 0;
    }
    long long enemy = 0;
    long long skills = 0;
    long long limit = 0;
    if (!parse_uint(tokens[0], &enemy)) {
        return 0;
    }
    if (!parse_uint(tokens[1], &skills)) {
        return 0;
    }
    if (!parse_uint(tokens[2], &limit)) {
        return 0;
    }
    out->enemy = enemy;
    out->skills = skills;
    out->limit = limit;
    return 1;
}

int params_in_range(const QuestParams *params) {
    if (!in_range_ll(params->enemy, 0, MAX_ENEMY)) {
        return 0;
    }
    if (!in_range_ll(params->skills, 0, MAX_SKILLS)) {
        return 0;
    }
    return in_range_ll(params->limit, MIN_TIME, MAX_TIME);
}
