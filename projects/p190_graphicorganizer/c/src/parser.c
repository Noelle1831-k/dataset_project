#include "app.h"

void copy_text(char *dest, size_t capacity, const char *source) {
    size_t length = strlen(source);
    if (length >= capacity) {
        length = capacity - 1;
    }
    if (length > 0) {
        memcpy(dest, source, length);
    }
    dest[length] = '\0';
}

int split_fields(const char *line, char fields[MAX_FIELDS][TOKEN_CAP]) {
    int count = 0;
    const char *cursor = line;
    while (*cursor != '\0') {
        while (*cursor != '\0' && isspace((unsigned char)*cursor)) {
            cursor += 1;
        }
        if (*cursor == '\0') {
            break;
        }
        const char *start = cursor;
        while (*cursor != '\0' && !isspace((unsigned char)*cursor)) {
            cursor += 1;
        }
        size_t length = (size_t)(cursor - start);
        if (count < MAX_FIELDS) {
            if (length >= TOKEN_CAP) {
                length = TOKEN_CAP - 1;
            }
            memcpy(fields[count], start, length);
            fields[count][length] = '\0';
        }
        count += 1;
    }
    return count;
}

int parse_int(const char *token, long long low, long long high, long long *value) {
    if (token == NULL || *token == '\0') {
        return 0;
    }
    const char *cursor = token;
    if (*cursor == '+' || *cursor == '-') {
        cursor += 1;
    }
    if (*cursor == '\0') {
        return 0;
    }
    while (*cursor != '\0') {
        if (!isdigit((unsigned char)*cursor)) {
            return 0;
        }
        cursor += 1;
    }
    char *end = NULL;
    errno = 0;
    long long parsed = strtoll(token, &end, 10);
    if (errno == ERANGE || end == token || *end != '\0') {
        return 0;
    }
    if (parsed < low || parsed > high) {
        return 0;
    }
    *value = parsed;
    return 1;
}

int valid_id(const char *token) {
    size_t length = strlen(token);
    if (length < 1 || length > 24) {
        return 0;
    }
    size_t index = 0;
    while (index < length) {
        unsigned char ch = (unsigned char)token[index];
        if (!isalnum(ch) && ch != '_' && ch != '-') {
            return 0;
        }
        index += 1;
    }
    return 1;
}

int valid_label(const char *token) {
    size_t length = strlen(token);
    return length >= 1 && length <= 40;
}

const char *parse_element(char fields[MAX_FIELDS][TOKEN_CAP], int count, Item *item) {
    if (count != 7) {
        return "SYNTAX";
    }
    if (!valid_id(fields[0])) {
        return "ARG";
    }
    long long low[5] = {-10000, -10000, 1, 1, 0};
    long long high[5] = {10000, 10000, 10000, 10000, 999};
    long long values[5];
    int index = 0;
    while (index < 5) {
        if (!parse_int(fields[index + 1], low[index], high[index], &values[index])) {
            return "ARG";
        }
        index += 1;
    }
    if (!valid_label(fields[6])) {
        return "ARG";
    }
    memset(item, 0, sizeof(Item));
    copy_text(item->id, ID_CAP, fields[0]);
    item->x = values[0];
    item->y = values[1];
    item->w = values[2];
    item->h = values[3];
    item->layer = values[4];
    copy_text(item->label, LABEL_CAP, fields[6]);
    return NULL;
}

const char *parse_layer(char fields[MAX_FIELDS][TOKEN_CAP], int count, long long *layer) {
    if (count == 0 || (count == 1 && strcmp(fields[0], "*") == 0)) {
        *layer = -1;
        return NULL;
    }
    if (count != 1) {
        return "SYNTAX";
    }
    long long value = 0;
    if (!parse_int(fields[0], 0, 999, &value)) {
        return "ARG";
    }
    *layer = value;
    return NULL;
}

const char *parse_rank(char fields[MAX_FIELDS][TOKEN_CAP], int count, long long *limit) {
    if (count != 1) {
        return "SYNTAX";
    }
    long long value = 0;
    if (!parse_int(fields[0], 1, 100000, &value)) {
        return "ARG";
    }
    *limit = value;
    return NULL;
}
