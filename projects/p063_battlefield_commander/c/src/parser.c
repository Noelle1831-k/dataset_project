#include "app.h"

#include <ctype.h>
#include <errno.h>

void app_fail(char *out, const char *code) {
    snprintf(out, OUT_CAP, "ERR %s", code);
}

void append_str(char *out, size_t cap, size_t *used, const char *text) {
    size_t length = strlen(text);
    if (*used + length < cap) {
        memcpy(out + *used, text, length);
        *used += length;
        out[*used] = '\0';
    }
}

void append_int(char *out, size_t cap, size_t *used, long long value) {
    char buffer[32];
    snprintf(buffer, sizeof(buffer), "%lld", value);
    append_str(out, cap, used, buffer);
}

int tokenize_line(char *line, char *tokens[], int capacity) {
    int count = 0;
    char *token = strtok(line, " \t\r\n");
    while (token != NULL && count < capacity) {
        tokens[count] = token;
        count += 1;
        token = strtok(NULL, " \t\r\n");
    }
    return count;
}

bool parse_integer(const char *token, long long low, long long high, long long *out) {
    if (token == NULL || token[0] == '\0') {
        return false;
    }
    size_t start = 0;
    if (token[0] == '+' || token[0] == '-') {
        start = 1;
    }
    if (token[start] == '\0') {
        return false;
    }
    for (size_t i = start; token[i] != '\0'; ++i) {
        if (!isdigit((unsigned char)token[i])) {
            return false;
        }
    }
    errno = 0;
    char *end = NULL;
    long long value = strtoll(token, &end, 10);
    if (errno != 0 || end == token || *end != '\0') {
        return false;
    }
    if (value < low || value > high) {
        return false;
    }
    *out = value;
    return true;
}

bool parse_id(const char *token) {
    if (token == NULL) {
        return false;
    }
    size_t length = strlen(token);
    if (length < 1 || length > 16) {
        return false;
    }
    if (token[0] < 'a' || token[0] > 'z') {
        return false;
    }
    for (size_t i = 1; i < length; ++i) {
        char ch = token[i];
        bool valid = (ch >= 'a' && ch <= 'z') || (ch >= '0' && ch <= '9') || ch == '_';
        if (!valid) {
            return false;
        }
    }
    return true;
}

bool parse_kind(const char *token) {
    if (token == NULL) {
        return false;
    }
    return strcmp(token, "INF") == 0 || strcmp(token, "CAV") == 0 ||
        strcmp(token, "ARC") == 0;
}

bool parse_sector(const char *token, int *out) {
    long long value = 0;
    if (!parse_integer(token, 0, SECTOR_COUNT - 1, &value)) {
        return false;
    }
    *out = (int)value;
    return true;
}
