#include "app.h"

static int blank_char(char value) {
    return value == ' ' || value == '\t' || value == '\r' || value == '\n';
}

int tokenize_line(const char *line, char tokens[][TOKEN_LEN], int capacity) {
    int count = 0;
    size_t index = 0;
    while (line[index] != '\0') {
        while (line[index] != '\0' && blank_char(line[index])) {
            index += 1;
        }
        if (line[index] == '\0') {
            break;
        }
        int length = 0;
        while (line[index] != '\0' && !blank_char(line[index])) {
            if (length < TOKEN_LEN - 1) {
                tokens[count][length] = line[index];
                length += 1;
            }
            index += 1;
        }
        tokens[count][length] = '\0';
        count += 1;
        if (count >= capacity) {
            break;
        }
    }
    return count;
}

int parse_int(const char *token, int *value) {
    size_t index = 0;
    int sign = 1;
    if (token[0] == '+' || token[0] == '-') {
        sign = token[0] == '-' ? -1 : 1;
        index = 1;
    }
    if (token[index] == '\0') {
        return 0;
    }
    long long parsed = 0;
    while (token[index] != '\0') {
        char current = token[index];
        if (current < '0' || current > '9') {
            return 0;
        }
        parsed = parsed * 10 + (current - '0');
        if (parsed > 1000000000LL) {
            return 0;
        }
        index += 1;
    }
    parsed *= sign;
    if (parsed < MIN_INT || parsed > MAX_INT) {
        return 0;
    }
    *value = (int)parsed;
    return 1;
}

int valid_id(int value) {
    return value >= 1 && value <= 1000000;
}

void lower_copy(const char *source, char *target) {
    size_t index = 0;
    while (source[index] != '\0' && index < TOKEN_LEN - 1) {
        char current = source[index];
        target[index] = (current >= 'A' && current <= 'Z') ? (char)(current + 32) : current;
        index += 1;
    }
    target[index] = '\0';
}

void upper_copy(const char *source, char *target) {
    size_t index = 0;
    while (source[index] != '\0' && index < TOKEN_LEN - 1) {
        char current = source[index];
        target[index] = (current >= 'a' && current <= 'z') ? (char)(current - 32) : current;
        index += 1;
    }
    target[index] = '\0';
}

int valid_mode(const char *mode) {
    char lowered[TOKEN_LEN];
    lower_copy(mode, lowered);
    return strcmp(lowered, "all") == 0 || strcmp(lowered, "open") == 0 ||
        strcmp(lowered, "done") == 0;
}

int parse_range(char tokens[][TOKEN_LEN], int count, int *low, int *high) {
    if (count == 2) {
        *low = 0;
        *high = MAX_INT;
        return 1;
    }
    if (count != 4) {
        return 0;
    }
    if (!parse_int(tokens[2], low) || !parse_int(tokens[3], high)) {
        return 0;
    }
    return *low >= 0 && *high >= *low && *high <= MAX_INT;
}

void rows_init(Rows *rows) {
    rows->count = 0;
}

void rows_add(Rows *rows, const char *line) {
    if (rows->count >= MAX_ROWS) {
        return;
    }
    snprintf(rows->lines[rows->count], LINE_LEN, "%s", line);
    rows->count += 1;
}
