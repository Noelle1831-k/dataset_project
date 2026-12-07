#include "app.h"

int split_tokens(char *line, char **tokens, int max_tokens) {
    int count = 0;
    char *cursor = line;
    while (*cursor != '\0') {
        while (*cursor != '\0' && isspace((unsigned char)*cursor)) {
            cursor++;
        }
        if (*cursor == '\0') {
            break;
        }
        if (count >= max_tokens) {
            return max_tokens;
        }
        tokens[count] = cursor;
        count++;
        while (*cursor != '\0' && !isspace((unsigned char)*cursor)) {
            cursor++;
        }
        if (*cursor != '\0') {
            *cursor = '\0';
            cursor++;
        }
    }
    return count;
}

int parse_int(const char *text, int *value) {
    if (text == NULL || *text == '\0') {
        return 0;
    }
    const char *cursor = text;
    int sign = 1;
    if (*cursor == '+' || *cursor == '-') {
        if (*cursor == '-') {
            sign = -1;
        }
        cursor++;
    }
    if (*cursor == '\0') {
        return 0;
    }
    long long result = 0;
    while (*cursor != '\0') {
        if (*cursor < '0' || *cursor > '9') {
            return 0;
        }
        result = result * 10 + (*cursor - '0');
        if (result > 1000000000LL) {
            return 0;
        }
        cursor++;
    }
    *value = (int)(sign * result);
    return 1;
}

int arg_count(int count, int expected) {
    return count == expected;
}

int owner_exists(const char *name) {
    return strcmp(name, "P1") == 0 || strcmp(name, "A1") == 0 || strcmp(name, "A2") == 0;
}

int valid_limit(const char *text, int low, int high, int *value) {
    int parsed = 0;
    if (!parse_int(text, &parsed)) {
        return 0;
    }
    if (parsed < low || parsed > high) {
        return 0;
    }
    *value = parsed;
    return 1;
}

void csv_ids(char *out, size_t capacity, const int *values, int count) {
    size_t used = 0;
    int index = 0;
    out[0] = '\0';
    while (index < count && used + 2 < capacity) {
        int wrote = snprintf(out + used, capacity - used, index == 0 ? "%d" : ",%d", values[index]);
        if (wrote < 0) {
            break;
        }
        used += (size_t)wrote;
        index++;
    }
}
