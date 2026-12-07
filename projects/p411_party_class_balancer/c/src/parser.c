#include "app.h"
#include <ctype.h>

int split_tokens(char *line, char **tokens, int max_tokens) {
    char *cursor = line;
    int count = 0;
    while (*cursor != '\0') {
        while (*cursor != '\0' && isspace((unsigned char)*cursor)) {
            cursor += 1;
        }
        if (*cursor == '\0') { break; }
        if (count < max_tokens) { tokens[count] = cursor; }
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

int parse_int(const char *text, int low, int high, int *out) {
    if (text == NULL || text[0] == '\0') { return 0; }
    int index = 0;
    int negative = 0;
    if (text[0] == '+' || text[0] == '-') {
        negative = text[0] == '-';
        index = 1;
    }
    if (text[index] == '\0') { return 0; }
    long long value = 0;
    while (text[index] != '\0') {
        char ch = text[index];
        if (ch < '0' || ch > '9') { return 0; }
        if (value > 1000000000LL) { return 0; }
        value = value * 10 + (ch - '0');
        index += 1;
    }
    if (negative) { value = -value; }
    if (value < low || value > high) { return 0; }
    *out = (int)value;
    return 1;
}

int valid_id(const char *text) {
    size_t length = strlen(text);
    if (length == 0 || length > MAX_ID) { return 0; }
    for (size_t index = 0; index < length; index += 1) {
        char ch = text[index];
        int alpha = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z');
        if (!alpha && !(ch >= '0' && ch <= '9') && ch != '_') { return 0; }
    }
    return 1;
}

int valid_role(const char *text) {
    return strcmp(text, "TANK") == 0 || strcmp(text, "HEAL") == 0 ||
           strcmp(text, "DPS") == 0 || strcmp(text, "SUPPORT") == 0;
}
