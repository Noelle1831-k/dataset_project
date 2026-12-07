#include "app.h"

#define INT_LIMIT 1000000000

char *qs_trim(char *text) {
    while (*text != '\0' && isspace((unsigned char)*text)) {
        text += 1;
    }
    char *end = text + strlen(text);
    while (end > text && isspace((unsigned char)end[-1])) {
        end -= 1;
    }
    end[0] = '\0';
    return text;
}

int split_fields(char *text, char *fields[], int max_fields) {
    int count = 0;
    char *start = text;
    char *cursor = text;
    while (*cursor != '\0') {
        if (*cursor == '|') {
            if (count >= max_fields) {
                return -1;
            }
            *cursor = '\0';
            fields[count] = qs_trim(start);
            count += 1;
            start = cursor + 1;
        }
        cursor += 1;
    }
    if (count >= max_fields) {
        return -1;
    }
    fields[count] = qs_trim(start);
    count += 1;
    return count;
}

bool parse_integer(const char *text, int *value) {
    char *token = qs_trim((char *)text);
    if (token[0] == '\0') {
        return false;
    }
    int sign = 1;
    size_t index = 0;
    if (token[0] == '+' || token[0] == '-') {
        if (token[0] == '-') {
            sign = -1;
        }
        index = 1;
    }
    if (token[index] == '\0') {
        return false;
    }
    long long amount = 0;
    for (; token[index] != '\0'; index += 1) {
        char ch = token[index];
        if (ch < '0' || ch > '9') {
            return false;
        }
        amount = amount * 10 + (ch - '0');
        if (amount > INT_LIMIT) {
            return false;
        }
    }
    *value = (int)amount * sign;
    return true;
}

bool valid_token(const char *text, int limit) {
    int length = (int)strlen(text);
    if (length < 1 || length > limit) {
        return false;
    }
    for (int index = 0; index < length; index += 1) {
        char ch = text[index];
        bool letter = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z');
        bool digit = ch >= '0' && ch <= '9';
        if (!(letter || digit || ch == '_' || ch == '-')) {
            return false;
        }
    }
    return true;
}

bool valid_id(const char *text) {
    return valid_token(text, 32);
}

bool valid_category(const char *text) {
    return valid_token(text, 30);
}

int parse_range(const char *text, int low, int high, bool *ok) {
    int value = 0;
    if (!parse_integer(text, &value) || value < low || value > high) {
        *ok = false;
        return 0;
    }
    *ok = true;
    return value;
}

void command_split(char *line, char *command, char *payload, size_t payload_size) {
    char *text = qs_trim(line);
    command[0] = '\0';
    payload[0] = '\0';
    if (text[0] == '\0') {
        return;
    }
    char *cursor = text;
    while (text[cursor - text] != '\0' && text[cursor - text] != ' ' && text[cursor - text] != '\t') {
        cursor += 1;
    }
    size_t head_length = (size_t)(cursor - text);
    size_t index = 0;
    while (index < head_length && index < 31) {
        command[index] = (char)toupper((unsigned char)text[index]);
        index += 1;
    }
    command[index] = '\0';
    if (*cursor != '\0') {
        cursor += 1;
        char *rest = qs_trim(cursor);
        size_t length = strlen(rest);
        if (length >= payload_size) {
            length = payload_size - 1;
        }
        memcpy(payload, rest, length);
        payload[length] = '\0';
    }
}
