#include "app.h"

int tokenize(char *line, char **tokens, int max_tokens) {
    int count = 0;
    char *cursor = line;
    while (*cursor != '\0') {
        while (*cursor != '\0' && isspace((unsigned char)*cursor)) {
            cursor += 1;
        }
        if (*cursor == '\0') {
            break;
        }
        if (count >= max_tokens) {
            break;
        }
        tokens[count] = cursor;
        count += 1;
        while (*cursor != '\0' && !isspace((unsigned char)*cursor)) {
            cursor += 1;
        }
        if (*cursor != '\0') {
            *cursor = '\0';
            cursor += 1;
        }
    }
    return count;
}

bool parse_int(const char *text, long long *value) {
    if (text == NULL || text[0] == '\0') {
        return false;
    }
    int index = 0;
    bool negative = false;
    if (text[0] == '+' || text[0] == '-') {
        negative = text[0] == '-';
        index = 1;
    }
    if (text[index] == '\0') {
        return false;
    }
    long long result = 0;
    while (text[index] != '\0') {
        char ch = text[index];
        if (ch < '0' || ch > '9') {
            return false;
        }
        result = result * 10 + (ch - '0');
        if (result > MAX_ABS) {
            return false;
        }
        index += 1;
    }
    *value = negative ? -result : result;
    return true;
}

bool numeric_args(char **tokens, int count, long long *values) {
    int index = 0;
    while (index < count) {
        long long value = 0;
        if (!parse_int(tokens[index + 1], &value)) {
            return false;
        }
        values[index] = value;
        index += 1;
    }
    return true;
}

bool parse_view(char **tokens, int count, ViewRequest *request) {
    if (count < 2) {
        return false;
    }
    int length = (int)strlen(tokens[1]);
    if (length <= 0 || length >= (int)sizeof(request->mode)) {
        return false;
    }
    int index = 0;
    while (index < length) {
        request->mode[index] = (char)tolower((unsigned char)tokens[1][index]);
        index += 1;
    }
    request->mode[length] = '\0';
    request->value = 0;
    request->has_value = false;
    if (strcmp(request->mode, "all") == 0 || strcmp(request->mode, "active") == 0
        || strcmp(request->mode, "done") == 0 || strcmp(request->mode, "stats") == 0) {
        return count == 2;
    }
    if (strcmp(request->mode, "id") == 0 || strcmp(request->mode, "rank") == 0) {
        if (count != 3) {
            return false;
        }
        long long value = 0;
        if (!parse_int(tokens[2], &value)) {
            return false;
        }
        if (strcmp(request->mode, "rank") == 0 && value < 1) {
            return false;
        }
        request->value = value;
        request->has_value = true;
        return true;
    }
    return false;
}

bool within(long long value, int low, int high) {
    return value >= low && value <= high;
}
