#include "app.h"

void strip_eol(char *line) {
    size_t size = strlen(line);
    if (size > 0 && line[size - 1] == '\n') {
        line[size - 1] = '\0';
        size -= 1;
    }
    if (size > 0 && line[size - 1] == '\r') {
        line[size - 1] = '\0';
    }
}

int line_blank(const char *line) {
    const char *p = line;
    while (*p != '\0') {
        if (*p != ' ' && *p != '\t' && *p != '\r' && *p != '\n') {
            return 0;
        }
        p += 1;
    }
    return 1;
}

int first_token(const char *line, char *token, int capacity) {
    const char *p = line;
    int size = 0;
    while (*p == ' ' || *p == '\t') {
        p += 1;
    }
    if (*p == '\0') {
        return 0;
    }
    while (*p != '\0' && *p != ' ' && *p != '\t') {
        if (size + 1 < capacity) {
            token[size] = *p;
            size += 1;
        }
        p += 1;
    }
    token[size] = '\0';
    return 1;
}

int split_fields(char *line, int count, char **fields, int capacity, int *rest_index) {
    char *p = line;
    int index = 0;
    if (capacity < count) {
        return 0;
    }
    while (*p == ' ' || *p == '\t') {
        p += 1;
    }
    while (index < count) {
        if (*p == '\0') {
            return 0;
        }
        fields[index] = p;
        while (*p != '\0' && *p != ' ' && *p != '\t') {
            p += 1;
        }
        if (*p == '\0') {
            if (index + 1 < count) {
                return 0;
            }
            *rest_index = (int)(p - line);
            return 1;
        }
        *p = '\0';
        p += 1;
        index += 1;
        if (index < count) {
            while (*p == ' ' || *p == '\t') {
                p += 1;
            }
        }
    }
    *rest_index = (int)(p - line);
    return 1;
}

int parse_uint(const char *token, int *value) {
    long long total = 0;
    const char *p = token;
    if (*p == '\0') {
        return 0;
    }
    while (*p != '\0') {
        if (*p < '0' || *p > '9') {
            return 0;
        }
        total = total * 10 + (*p - '0');
        if (total > 2147483647LL) {
            return 0;
        }
        p += 1;
    }
    *value = (int)total;
    return 1;
}

int fixed_fields(char *line, int count, char **fields, int capacity) {
    int rest_index = 0;
    if (!split_fields(line, count, fields, capacity, &rest_index)) {
        return 0;
    }
    if (!line_blank(line + rest_index)) {
        return 0;
    }
    return 1;
}

const char *status_code(Status status) {
    if (status == STATUS_ARG) {
        return "ERR ARG";
    }
    if (status == STATUS_ID) {
        return "ERR ID";
    }
    if (status == STATUS_EXISTS) {
        return "ERR EXISTS";
    }
    if (status == STATUS_NOENT) {
        return "ERR NOENT";
    }
    if (status == STATUS_RANGE) {
        return "ERR RANGE";
    }
    if (status == STATUS_EMPTY) {
        return "ERR EMPTY";
    }
    if (status == STATUS_RANK) {
        return "ERR RANK";
    }
    if (status == STATUS_UNDO) {
        return "ERR UNDO";
    }
    if (status == STATUS_CMD) {
        return "ERR CMD";
    }
    return "ERR ARG";
}
