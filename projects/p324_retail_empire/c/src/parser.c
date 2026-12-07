#include "app.h"

static int space_char(char ch) {
    if (ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n') {
        return 1;
    }
    if (ch == '\v' || ch == '\f') {
        return 1;
    }
    return 0;
}

int split_words(char *scratch, char *words[], int max_words) {
    int count = 0;
    char *cursor = scratch;
    while (*cursor != '\0') {
        while (*cursor != '\0' && space_char(*cursor)) {
            cursor += 1;
        }
        if (*cursor == '\0') {
            break;
        }
        if (count >= max_words) {
            break;
        }
        words[count] = cursor;
        count += 1;
        while (*cursor != '\0' && !space_char(*cursor)) {
            cursor += 1;
        }
        if (*cursor != '\0') {
            *cursor = '\0';
            cursor += 1;
        }
    }
    return count;
}

void upper_copy(const char *source, char *target, size_t size) {
    size_t index = 0;
    while (source[index] != '\0' && index + 1 < size) {
        target[index] = (char)toupper((unsigned char)source[index]);
        index += 1;
    }
    target[index] = '\0';
}

void lower_copy(const char *source, char *target, size_t size) {
    size_t index = 0;
    while (source[index] != '\0' && index + 1 < size) {
        target[index] = (char)tolower((unsigned char)source[index]);
        index += 1;
    }
    target[index] = '\0';
}

int is_known_command(const char *verb) {
    static const char *names[] = {
        "INIT", "ADD", "PRICE", "BUY", "MARKET",
        "STEP", "UNDO", "RANK", "STATS", "QUIT"
    };
    size_t index = 0;
    for (index = 0; index < sizeof(names) / sizeof(names[0]); index += 1) {
        if (strcmp(verb, names[index]) == 0) {
            return 1;
        }
    }
    return 0;
}

int parse_integer(const char *token, long long low, long long high,
                  const char *code, long long *value, const char **err) {
    const char *cursor = token;
    int sign = 1;
    long long acc = 0;
    if (*cursor == '-') {
        sign = -1;
        cursor += 1;
    } else if (*cursor == '+') {
        cursor += 1;
    }
    if (*cursor == '\0') {
        *err = "ERR INT";
        return 0;
    }
    while (*cursor != '\0') {
        if (*cursor < '0' || *cursor > '9') {
            *err = "ERR INT";
            return 0;
        }
        acc = acc * 10 + (long long)(*cursor - '0');
        if (acc > 1000000000000LL) {
            *err = code;
            return 0;
        }
        cursor += 1;
    }
    acc = acc * sign;
    if (acc < low || acc > high) {
        *err = code;
        return 0;
    }
    *value = acc;
    return 1;
}

int parse_word(const char *token, size_t max_len, char *target, size_t size,
               const char **err) {
    size_t length = strlen(token);
    size_t index = 0;
    if (length == 0 || length > max_len) {
        *err = "ERR ARGS";
        return 0;
    }
    for (index = 0; index < length; index += 1) {
        if (token[index] == '|' || token[index] == ',') {
            *err = "ERR ARGS";
            return 0;
        }
    }
    if (length + 1 > size) {
        *err = "ERR ARGS";
        return 0;
    }
    memcpy(target, token, length + 1);
    return 1;
}

int expect_args(int count, int expected, const char **err) {
    if (count != expected) {
        *err = "ERR ARGS";
        return 0;
    }
    return 1;
}

void emit_line(char *buf, size_t size, size_t *used, const char *fmt, ...) {
    char temp[320];
    size_t length = 0;
    va_list args;
    va_start(args, fmt);
    vsnprintf(temp, sizeof(temp), fmt, args);
    va_end(args);
    length = strlen(temp);
    if (*used + length + 1 < size) {
        memcpy(buf + *used, temp, length);
        *used += length;
        buf[*used] = '\n';
        *used += 1;
        buf[*used] = '\0';
    }
}
