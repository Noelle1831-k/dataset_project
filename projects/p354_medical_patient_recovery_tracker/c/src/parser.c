#include "app.h"

int tokenize(char *line, char *tokens[], int max_tokens) {
    int count = 0;
    int inside = 0;
    size_t i = 0;
    while (line[i] != '\0') {
        char ch = line[i];
        if (ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n') {
            line[i] = '\0';
            inside = 0;
        } else if (!inside) {
            if (count >= max_tokens) {
                break;
            }
            tokens[count] = &line[i];
            count += 1;
            inside = 1;
        }
        i += 1;
    }
    return count;
}

int is_int_text(const char *text) {
    if (text == NULL || text[0] == '\0') {
        return 0;
    }
    size_t i = 0;
    if (text[0] == '-' || text[0] == '+') {
        i = 1;
        if (text[1] == '\0') {
            return 0;
        }
    }
    while (text[i] != '\0') {
        if (text[i] < '0' || text[i] > '9') {
            return 0;
        }
        i += 1;
    }
    return 1;
}

int to_int(const char *text, long long *out) {
    if (!is_int_text(text)) {
        return 0;
    }
    long long sign = 1;
    size_t i = 0;
    if (text[0] == '-') {
        sign = -1;
        i = 1;
    } else if (text[0] == '+') {
        i = 1;
    }
    long long acc = 0;
    while (text[i] != '\0') {
        acc = acc * 10 + (long long)(text[i] - '0');
        i += 1;
    }
    *out = sign * acc;
    return 1;
}

int in_range(long long value, long long low, long long high) {
    if (value < low) {
        return 0;
    }
    if (value > high) {
        return 0;
    }
    return 1;
}

int valid_plan(const char *token) {
    if (token == NULL) {
        return 0;
    }
    if (strcmp(token, "cardiac") == 0) {
        return 1;
    }
    if (strcmp(token, "ortho") == 0) {
        return 1;
    }
    if (strcmp(token, "neuro") == 0) {
        return 1;
    }
    if (strcmp(token, "resp") == 0) {
        return 1;
    }
    return 0;
}

int valid_kind(const char *token) {
    if (token == NULL) {
        return 0;
    }
    return strcmp(token, "adh") == 0 || strcmp(token, "phy") == 0
        || strcmp(token, "fol") == 0;
}

int valid_op(const char *token) {
    if (token == NULL) {
        return 0;
    }
    if (strcmp(token, "lt") == 0) {
        return 1;
    }
    if (strcmp(token, "le") == 0) {
        return 1;
    }
    if (strcmp(token, "eq") == 0) {
        return 1;
    }
    if (strcmp(token, "ge") == 0) {
        return 1;
    }
    return strcmp(token, "gt") == 0;
}

int valid_num_field(const char *token) {
    if (token == NULL) {
        return 0;
    }
    if (strcmp(token, "age") == 0) {
        return 1;
    }
    if (strcmp(token, "adh") == 0) {
        return 1;
    }
    if (strcmp(token, "phy") == 0) {
        return 1;
    }
    if (strcmp(token, "fol") == 0) {
        return 1;
    }
    return strcmp(token, "score") == 0;
}

int valid_text_field(const char *token) {
    if (token == NULL) {
        return 0;
    }
    return strcmp(token, "name") == 0 || strcmp(token, "plan") == 0;
}

int compare_values(long long left, const char *op, long long right) {
    if (strcmp(op, "lt") == 0) {
        return left < right;
    }
    if (strcmp(op, "le") == 0) {
        return left <= right;
    }
    if (strcmp(op, "eq") == 0) {
        return left == right;
    }
    if (strcmp(op, "ge") == 0) {
        return left >= right;
    }
    return left > right;
}
