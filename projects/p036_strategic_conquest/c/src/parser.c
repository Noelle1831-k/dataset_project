#include "app.h"

int tokenize(char *line, char *tokens[], int capacity) {
    int count = 0;
    int i = 0;
    while (line[i] != '\0') {
        while (line[i] != '\0' && (line[i] == ' ' || line[i] == '\t' ||
               line[i] == '\r' || line[i] == '\n' || line[i] == '\v' || line[i] == '\f')) {
            i += 1;
        }
        if (line[i] == '\0') {
            break;
        }
        if (count >= capacity) {
            break;
        }
        int start = i;
        while (line[i] != '\0' && !(line[i] == ' ' || line[i] == '\t' ||
               line[i] == '\r' || line[i] == '\n' || line[i] == '\v' || line[i] == '\f')) {
            i += 1;
        }
        tokens[count] = &line[start];
        count += 1;
        if (line[i] != '\0') {
            line[i] = '\0';
            i += 1;
        }
    }
    return count;
}

bool parse_int(const char *text, int *value) {
    int pos = 0;
    int sign = 1;
    if (text[pos] == '+') {
        pos += 1;
    } else if (text[pos] == '-') {
        sign = -1;
        pos += 1;
    }
    if (text[pos] == '\0' || strlen(text + pos) > 9) {
        return false;
    }
    long long total = 0;
    while (text[pos] != '\0') {
        char ch = text[pos];
        if (ch < '0' || ch > '9') {
            return false;
        }
        total = total * 10 + (ch - '0');
        pos += 1;
    }
    *value = (int)(sign * total);
    return true;
}

bool valid_empire_name(const char *text) {
    size_t length = strlen(text);
    if (length == 0 || length > 15) {
        return false;
    }
    for (size_t i = 0; i < length; ++i) {
        char ch = text[i];
        bool letter = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z');
        bool digit = ch >= '0' && ch <= '9';
        if (!letter && !digit && ch != '_') {
            return false;
        }
    }
    return true;
}

const char *terrain_name(int code) {
    static const char *names[5] = {"PLAIN", "FOREST", "HILL", "MOUNTAIN", "WATER"};
    if (code < 0 || code >= 5) {
        return names[0];
    }
    return names[code];
}

int defense_bonus(int code) {
    static const int values[5] = {0, 1, 2, 4, 0};
    if (code < 0 || code >= 5) {
        return 0;
    }
    return values[code];
}

int clamp_int(int value, int low, int high) {
    if (value < low) {
        return low;
    }
    if (value > high) {
        return high;
    }
    return value;
}

void to_upper(char *text) {
    for (int i = 0; text[i] != '\0'; ++i) {
        if (text[i] >= 'a' && text[i] <= 'z') {
            text[i] = (char)(text[i] - 'a' + 'A');
        }
    }
}
