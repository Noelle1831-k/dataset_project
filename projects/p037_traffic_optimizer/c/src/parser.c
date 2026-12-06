#include "app.h"
#include <ctype.h>
#include <stdarg.h>

int parse_line(char *line, char **command, char **args, int *argc) {
    size_t length = strlen(line);
    while (length > 0 && isspace((unsigned char)line[length - 1])) {
        line[length - 1] = '\0';
        length -= 1;
    }
    char *cursor = line;
    while (*cursor != '\0' && isspace((unsigned char)*cursor)) {
        cursor += 1;
    }
    if (*cursor == '\0') {
        return 0;
    }
    *command = NULL;
    *argc = 0;
    while (*cursor != '\0') {
        while (*cursor != '\0' && isspace((unsigned char)*cursor)) {
            cursor += 1;
        }
        if (*cursor == '\0') {
            break;
        }
        char *token = cursor;
        while (*cursor != '\0' && !isspace((unsigned char)*cursor)) {
            cursor += 1;
        }
        if (*cursor != '\0') {
            *cursor = '\0';
            cursor += 1;
        }
        if (*command == NULL) {
            *command = token;
        } else if (*argc < MAX_ARGS) {
            args[*argc] = token;
            *argc += 1;
        }
    }
    return 1;
}

int parse_int_token(const char *token, long long *value) {
    if (token == NULL || *token == '\0') {
        return 0;
    }
    bool negative = false;
    int pos = 0;
    if (token[0] == '+' || token[0] == '-') {
        negative = token[0] == '-';
        pos = 1;
    }
    if (token[pos] == '\0') {
        return 0;
    }
    unsigned long long acc = 0;
    while (token[pos] != '\0') {
        char ch = token[pos];
        if (ch < '0' || ch > '9') {
            return 0;
        }
        unsigned long long digit = (unsigned long long)(ch - '0');
        if (acc > (9223372036854775807ULL - digit) / 10ULL) {
            return 0;
        }
        acc = acc * 10ULL + digit;
        pos += 1;
    }
    if (!negative) {
        *value = (long long)acc;
    } else {
        *value = -(long long)acc;
    }
    return 1;
}

int parse_ints(char **args, int argc, long long *values) {
    int i = 0;
    while (i < argc) {
        if (!parse_int_token(args[i], &values[i])) {
            return 0;
        }
        i += 1;
    }
    return 1;
}

int in_range(long long value, long long low, long long high) {
    return value >= low && value <= high;
}

int valid_mode(const char *mode) {
    return strcmp(mode, "fastest") == 0 || strcmp(mode, "shortest") == 0 ||
           strcmp(mode, "balanced") == 0;
}

int argument_count(int argc, int expected) {
    return argc == expected;
}

void set_output(char *out, size_t cap, const char *text) {
    if (cap == 0) {
        return;
    }
    snprintf(out, cap, "%s", text);
}

void append_output(char *out, size_t cap, const char *format, ...) {
    size_t used = strlen(out);
    if (used + 1 >= cap) {
        return;
    }
    va_list values;
    va_start(values, format);
    int written = vsnprintf(out + used, cap - used, format, values);
    va_end(values);
    if (written < 0) {
        out[used] = '\0';
    }
}
