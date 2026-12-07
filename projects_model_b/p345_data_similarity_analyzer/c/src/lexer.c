#include "common.h"
int lex_split(char *line, char **parts, int capacity) {
    int count = 0;
    char *cursor = strtok(line, " \t\r\n");
    while (cursor != NULL && count < capacity) {
        parts[count++] = cursor;
        cursor = strtok(NULL, " \t\r\n");
    }
    return count;
}
int lex_parse_uint(const char *text, i64 low, i64 high, i64 *value) {
    if (text == NULL || *text == '\0') {
        return 0;
    }
    i64 number = 0;
    const char *cursor = text;
    while (*cursor != '\0') {
        if (*cursor < '0' || *cursor > '9') {
            return 0;
        }
        number = number * 10 + (*cursor - '0');
        if (number > high) {
            return 0;
        }
        cursor++;
    }
    if (number < low) {
        return 0;
    }
    *value = number;
    return 1;
}
bool lex_valid_name(const char *text, int limit) {
    int length = 0;
    if (text == NULL) {
        return false;
    }
    while (text[length] != '\0') {
        char ch = text[length];
        bool safe = (ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z') ||
                    (ch >= '0' && ch <= '9') || ch == '_' || ch == '-';
        if (!safe || length >= limit) {
            return false;
        }
        length++;
    }
    return length > 0;
}
void lex_command(const char *text, char *out, int capacity) {
    int index = 0;
    while (text[index] != '\0' && index + 1 < capacity) {
        char ch = text[index];
        if (ch >= 'a' && ch <= 'z') {
            ch = (char)(ch - 'a' + 'A');
        }
        out[index] = ch;
        index++;
    }
    out[index] = '\0';
}
bool lex_metric(const char *text, char *out, int capacity) {
    int index = 0;
    while (text[index] != '\0' && index + 1 < capacity) {
        char ch = text[index];
        if (ch >= 'A' && ch <= 'Z') {
            ch = (char)(ch - 'A' + 'a');
        }
        out[index] = ch;
        index++;
    }
    out[index] = '\0';
    return strcmp(out, "jaccard") == 0 || strcmp(out, "cosine") == 0;
}
