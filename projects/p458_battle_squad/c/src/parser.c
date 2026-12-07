#include "app.h"

static int parser_space(char ch) {
    if (ch == ' ' || ch == '\t' || ch == '\n' || ch == '\r') {
        return 1;
    }
    return 0;
}

int parser_split(char *line, char tokens[][MAX_TOKEN_LEN]) {
    int count = 0;
    int index = 0;
    while (line[index] != '\0') {
        while (line[index] != '\0' && parser_space(line[index])) {
            index += 1;
        }
        if (line[index] == '\0') {
            break;
        }
        int length = 0;
        while (line[index] != '\0' && !parser_space(line[index]) && length < MAX_TOKEN_LEN - 1) {
            tokens[count][length] = line[index];
            length += 1;
            index += 1;
        }
        tokens[count][length] = '\0';
        count += 1;
        if (count >= MAX_TOKENS) {
            break;
        }
    }
    return count;
}

int parser_parse_int(const char *token, int low, int high, int *value) {
    int index = 0;
    int negative = 0;
    if (token[0] == '\0') {
        return 0;
    }
    if (token[0] == '+' || token[0] == '-') {
        negative = token[0] == '-';
        index = 1;
    }
    if (token[index] == '\0') {
        return 0;
    }
    long long number = 0;
    while (token[index] != '\0') {
        if (token[index] < '0' || token[index] > '9') {
            return 0;
        }
        number = number * 10 + (token[index] - '0');
        if (number > 1000000000LL) {
            return 0;
        }
        index += 1;
    }
    if (negative) {
        number = -number;
    }
    if (number < low || number > high) {
        return 0;
    }
    *value = (int)number;
    return 1;
}

int parser_parse_role(const char *token, int *role) {
    if (strcmp(token, "TANK") == 0) {
        *role = ROLE_TANK;
        return 1;
    }
    if (strcmp(token, "DPS") == 0) {
        *role = ROLE_DPS;
        return 1;
    }
    if (strcmp(token, "SUPPORT") == 0) {
        *role = ROLE_SUPPORT;
        return 1;
    }
    return 0;
}

const char *parser_role_name(int role) {
    if (role == ROLE_TANK) {
        return "TANK";
    }
    if (role == ROLE_DPS) {
        return "DPS";
    }
    if (role == ROLE_SUPPORT) {
        return "SUPPORT";
    }
    return "UNKNOWN";
}

void parser_command(const char *token, char *out) {
    int index = 0;
    while (token[index] != '\0') {
        if (token[index] >= 'a' && token[index] <= 'z') {
            out[index] = (char)(token[index] - 'a' + 'A');
        } else {
            out[index] = token[index];
        }
        index += 1;
    }
    out[index] = '\0';
}

int parser_is_all(const char *token) {
    return strcmp(token, "ALL") == 0;
}
