#include "app.h"

int split_fields(char *line, char *fields[], int max_fields) {
    int count = 0;
    char *token = strtok(line, " \t\r\n");
    while (token != NULL && count < max_fields) {
        fields[count] = token;
        count += 1;
        token = strtok(NULL, " \t\r\n");
    }
    return count;
}

void upper_ascii(char *value) {
    int index = 0;
    while (value[index] != '\0') {
        char ch = value[index];
        if (ch >= 'a' && ch <= 'z') {
            value[index] = (char)(ch - 'a' + 'A');
        }
        index += 1;
    }
}

int normalize_token(const char *raw, char *out, int cap) {
    int used = 0;
    int index = 0;
    while (raw[index] != '\0') {
        char ch = raw[index];
        if (ch >= 'A' && ch <= 'Z') {
            ch = (char)(ch - 'A' + 'a');
        }
        bool alpha = ch >= 'a' && ch <= 'z';
        bool digit = ch >= '0' && ch <= '9';
        if (alpha || digit || ch == '\'') {
            if (used + 1 >= cap) {
                return -1;
            }
            out[used] = ch;
            used += 1;
        }
        index += 1;
    }
    out[used] = '\0';
    return used > 0 ? 1 : 0;
}

int normalize_words(char *parts[], int count, char *out, int cap) {
    int used = 0;
    int index;
    out[0] = '\0';
    for (index = 0; index < count; index += 1) {
        char token[MAX_WORD_LEN];
        int result = normalize_token(parts[index], token, MAX_WORD_LEN);
        if (result < 0) {
            return -1;
        }
        if (result == 0) {
            continue;
        }
        int length = (int)strlen(token);
        if (used + length + (used > 0 ? 1 : 0) + 1 >= cap) {
            return -1;
        }
        if (used > 0) {
            out[used] = ' ';
            used += 1;
        }
        memcpy(out + used, token, (size_t)length);
        used += length;
        out[used] = '\0';
    }
    return used > 0 ? 1 : 0;
}

int parse_integer(const char *token, int *value) {
    int index = 0;
    int total = 0;
    if (token[0] == '\0') {
        return 0;
    }
    if (token[0] == '+' || token[0] == '-') {
        index = 1;
    }
    if (token[index] == '\0') {
        return 0;
    }
    while (token[index] != '\0') {
        char ch = token[index];
        if (ch < '0' || ch > '9') {
            return 0;
        }
        int digit = ch - '0';
        if (total > (INT_LIMIT - digit) / 10) {
            return 0;
        }
        total = total * 10 + digit;
        index += 1;
    }
    *value = token[0] == '-' ? -total : total;
    return 1;
}

int positive_int(const char *token, int *value) {
    int parsed = 0;
    if (!parse_integer(token, &parsed) || parsed <= 0) {
        return 0;
    }
    *value = parsed;
    return 1;
}

int valid_id(const char *value) {
    int index = 0;
    int length = (int)strlen(value);
    if (length == 0 || length > MAX_ID) {
        return 0;
    }
    while (value[index] != '\0') {
        char ch = value[index];
        bool lower = ch >= 'a' && ch <= 'z';
        bool upper = ch >= 'A' && ch <= 'Z';
        bool digit = ch >= '0' && ch <= '9';
        if (!(lower || upper || digit || ch == '_' || ch == '-')) {
            return 0;
        }
        index += 1;
    }
    return 1;
}
