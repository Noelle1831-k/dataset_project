#include "app.h"

#include <ctype.h>

int tokenize_line(const char *line, char tokens[][TOKEN_LEN], int max_tokens) {
    int count = 0;
    const char *cursor = line;
    while (*cursor != '\0' && count < max_tokens) {
        while (*cursor != '\0' && isspace((unsigned char)*cursor)) {
            cursor++;
        }
        if (*cursor == '\0') {
            break;
        }
        int length = 0;
        while (*cursor != '\0' && !isspace((unsigned char)*cursor)) {
            if (length < TOKEN_LEN - 1) {
                tokens[count][length] = *cursor;
                length++;
            }
            cursor++;
        }
        tokens[count][length] = '\0';
        count++;
    }
    return count;
}

int parse_int(const char *text, int *out) {
    if (text == NULL || *text == '\0' || *text == '+') {
        return 0;
    }
    const char *cursor = text;
    int negative = 0;
    if (*cursor == '-') {
        negative = 1;
        cursor++;
    }
    if (*cursor == '\0') {
        return 0;
    }
    long long value = 0;
    while (*cursor != '\0') {
        if (*cursor < '0' || *cursor > '9') {
            return 0;
        }
        value = value * 10 + (*cursor - '0');
        if (value > 1000000000LL) {
            return 0;
        }
        cursor++;
    }
    if (negative) {
        value = -value;
    }
    *out = (int)value;
    return 1;
}

int in_range(int value, int low, int high) {
    return value >= low && value <= high;
}

int normalize_title(char tokens[][TOKEN_LEN], int start, int count, char *out) {
    int length = 0;
    for (int index = start; index < count; index++) {
        if (index > start) {
            if (length >= TITLE_LEN - 1) {
                return 0;
            }
            out[length] = ' ';
            length++;
        }
        for (int pos = 0; tokens[index][pos] != '\0'; pos++) {
            if (length >= TITLE_LEN - 1) {
                return 0;
            }
            out[length] = tokens[index][pos];
            length++;
        }
    }
    if (length < 1 || length > 80) {
        return 0;
    }
    for (int index = 0; index < length; index++) {
        if (out[index] < 32 || out[index] > 126) {
            return 0;
        }
    }
    out[length] = '\0';
    return 1;
}

int parse_add(char tokens[][TOKEN_LEN], int count, Task *out) {
    if (count < 5) {
        return 0;
    }
    int id = 0;
    int priority = 0;
    int duration = 0;
    int deadline = 0;
    if (!parse_int(tokens[0], &id) || !parse_int(tokens[1], &priority)) {
        return 0;
    }
    if (!parse_int(tokens[2], &duration) || !parse_int(tokens[3], &deadline)) {
        return 0;
    }
    if (!in_range(id, 1, 999999) || !in_range(priority, 1, 5)) {
        return 0;
    }
    if (!in_range(duration, 1, 1440) || !in_range(deadline, 0, 20000)) {
        return 0;
    }
    if (!normalize_title(tokens, 4, count, out->title)) {
        return 0;
    }
    out->id = id;
    out->priority = priority;
    out->duration = duration;
    out->deadline = deadline;
    out->done = 0;
    return 1;
}

int parse_update(char tokens[][TOKEN_LEN], int count, int *id, int *priority, int *duration, int *deadline) {
    if (count != 4) {
        return 0;
    }
    if (!parse_int(tokens[0], id) || !parse_int(tokens[1], priority)) {
        return 0;
    }
    if (!parse_int(tokens[2], duration) || !parse_int(tokens[3], deadline)) {
        return 0;
    }
    if (!in_range(*id, 1, 999999) || !in_range(*priority, 1, 5)) {
        return 0;
    }
    if (!in_range(*duration, 1, 1440) || !in_range(*deadline, 0, 20000)) {
        return 0;
    }
    return 1;
}

int parse_id_arg(char tokens[][TOKEN_LEN], int count, int *out) {
    if (count != 1) {
        return 0;
    }
    int id = 0;
    if (!parse_int(tokens[0], &id)) {
        return 0;
    }
    if (!in_range(id, 1, 999999)) {
        return 0;
    }
    *out = id;
    return 1;
}

int parse_status(const char *text, char *out) {
    int length = 0;
    while (text[length] != '\0' && length < 7) {
        char ch = text[length];
        if (ch >= 'a' && ch <= 'z') {
            ch = (char)(ch - 'a' + 'A');
        }
        out[length] = ch;
        length++;
    }
    out[length] = '\0';
    if (strcmp(out, "TODO") == 0 || strcmp(out, "DONE") == 0 || strcmp(out, "ALL") == 0) {
        return 1;
    }
    return 0;
}
