#include "app.h"

bool is_blank(const char *line) {
    size_t i = 0;
    while (line[i] != '\0') {
        char ch = line[i];
        if (ch != ' ' && ch != '\t' && ch != '\r' && ch != '\n') {
            return false;
        }
        i++;
    }
    return true;
}

int tokenize(char *line, char *tokens[], int max) {
    int count = 0;
    size_t i = 0;
    while (line[i] != '\0') {
        while (line[i] == ' ' || line[i] == '\t' || line[i] == '\r' ||
               line[i] == '\n') {
            line[i] = '\0';
            i++;
        }
        if (line[i] == '\0') {
            break;
        }
        if (count >= max) {
            break;
        }
        tokens[count] = &line[i];
        count++;
        while (line[i] != '\0' && line[i] != ' ' && line[i] != '\t' &&
               line[i] != '\r' && line[i] != '\n') {
            i++;
        }
        if (line[i] != '\0') {
            line[i] = '\0';
            i++;
        }
    }
    return count;
}

static bool is_ident(const char *text, size_t limit) {
    size_t len = strlen(text);
    if (len == 0 || len > limit) {
        return false;
    }
    for (size_t i = 0; i < len; i++) {
        char ch = text[i];
        bool alpha = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z');
        bool digit = ch >= '0' && ch <= '9';
        if (!alpha && !digit && ch != '_') {
            return false;
        }
    }
    return true;
}

bool is_id(const char *text) {
    return is_ident(text, MAX_ID);
}

bool is_tag(const char *text) {
    return is_ident(text, MAX_TAG);
}

bool parse_int(const char *text, int lo, int hi, int *out) {
    size_t len = strlen(text);
    if (len == 0 || len > 10) {
        return false;
    }
    size_t start = 0;
    bool negative = false;
    if (text[0] == '+' || text[0] == '-') {
        negative = text[0] == '-';
        start = 1;
    }
    if (len - start == 0 || len - start > 9) {
        return false;
    }
    long long value = 0;
    for (size_t i = start; i < len; i++) {
        if (text[i] < '0' || text[i] > '9') {
            return false;
        }
        value = value * 10 + (text[i] - '0');
    }
    if (negative) {
        value = -value;
    }
    if (value < (long long)lo || value > (long long)hi) {
        return false;
    }
    *out = (int)value;
    return true;
}

bool parse_tag_filter(const char *text) {
    if (strcmp(text, "*") == 0) {
        return true;
    }
    return is_tag(text);
}
