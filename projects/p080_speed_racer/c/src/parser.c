#include "app.h"

#define INT_LIMIT 9007199254740991LL

static const char *const MODE_NAMES[3] = {"S", "T", "M"};
static const char *const TRACK_NAMES[4] = {"PLAIN", "ALPINE", "COASTAL", "URBAN"};
static const char *const WEATHER_NAMES[3] = {"CLEAR", "WET", "STORM"};

const char *mode_name(int index) {
    return MODE_NAMES[index];
}

const char *track_name(int index) {
    return TRACK_NAMES[index];
}

const char *weather_name(int index) {
    return WEATHER_NAMES[index];
}

static int equals_ignoring_case(const char *text, const char *upper) {
    int i = 0;
    while (text[i] != '\0' && upper[i] != '\0') {
        char ch = text[i];
        if (ch >= 'a' && ch <= 'z') {
            ch = (char)(ch - 'a' + 'A');
        }
        if (ch != upper[i]) {
            return 0;
        }
        i += 1;
    }
    return text[i] == '\0' && upper[i] == '\0';
}

int mode_index(const char *text) {
    for (int i = 0; i < 3; i += 1) {
        if (equals_ignoring_case(text, MODE_NAMES[i])) {
            return i;
        }
    }
    return -1;
}

int track_index(const char *text) {
    for (int i = 0; i < 4; i += 1) {
        if (equals_ignoring_case(text, TRACK_NAMES[i])) {
            return i;
        }
    }
    return -1;
}

int weather_index(const char *text) {
    for (int i = 0; i < 3; i += 1) {
        if (equals_ignoring_case(text, WEATHER_NAMES[i])) {
            return i;
        }
    }
    return -1;
}

int parse_int(const char *text, long long *out) {
    if (text == NULL || text[0] == '\0') {
        return 0;
    }
    int start = 0;
    int sign = 1;
    if (text[0] == '+' || text[0] == '-') {
        if (text[0] == '-') {
            sign = -1;
        }
        start = 1;
    }
    if (text[start] == '\0') {
        return 0;
    }
    long long value = 0;
    for (int i = start; text[i] != '\0'; i += 1) {
        char ch = text[i];
        if (ch < '0' || ch > '9') {
            return 0;
        }
        value = value * 10 + (long long)(ch - '0');
        if (value > INT_LIMIT) {
            return 0;
        }
    }
    *out = value * (long long)sign;
    return 1;
}

int parse_bounded(const char *text, long long low, long long high, int *out) {
    long long value = 0;
    if (!parse_int(text, &value)) {
        return 0;
    }
    if (value < low || value > high) {
        return 0;
    }
    *out = (int)value;
    return 1;
}

int valid_id(const char *text) {
    if (text == NULL) {
        return 0;
    }
    size_t len = strlen(text);
    if (len == 0 || len >= ID_LEN) {
        return 0;
    }
    for (size_t i = 0; i < len; i += 1) {
        if (text[i] == ' ' || text[i] == '\t') {
            return 0;
        }
    }
    return 1;
}

int tokenize(char *line, char *tokens[], int max_tokens) {
    int count = 0;
    char *cursor = line;
    while (*cursor != '\0') {
        while (*cursor == ' ' || *cursor == '\t' || *cursor == '\n' || *cursor == '\r') {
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
        while (*cursor != '\0' && *cursor != ' ' && *cursor != '\t' &&
               *cursor != '\n' && *cursor != '\r') {
            cursor += 1;
        }
        if (*cursor != '\0') {
            *cursor = '\0';
            cursor += 1;
        }
    }
    return count;
}

int text_is(const char *text, const char *upper) {
    return equals_ignoring_case(text, upper);
}

void print_err(const char *code) {
    printf("ERR %s\n", code);
}
