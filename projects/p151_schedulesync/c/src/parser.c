#include "app.h"

#include <ctype.h>
#include <errno.h>

int tokenize_line(char *line, char **tokens, int capacity) {
    int count = 0;
    char *token = strtok(line, " \t\r\n\v\f");
    while (token != NULL) {
        if (count >= capacity) {
            break;
        }
        tokens[count] = token;
        count += 1;
        token = strtok(NULL, " \t\r\n\v\f");
    }
    return count;
}

bool parse_long(const char *text, long long low, long long high,
                long long *value) {
    char *end = NULL;
    long long parsed = 0;
    if (text == NULL || *text == '\0') {
        return false;
    }
    errno = 0;
    parsed = strtoll(text, &end, 10);
    if (end == text || *end != '\0' || errno == ERANGE) {
        return false;
    }
    if (parsed < low || parsed > high) {
        return false;
    }
    *value = parsed;
    return true;
}

bool valid_word(const char *text, size_t limit) {
    size_t length = 0;
    if (text == NULL || *text == '\0') {
        return false;
    }
    length = strlen(text);
    if (length > limit) {
        return false;
    }
    for (size_t index = 0; index < length; index += 1) {
        unsigned char ch = (unsigned char)text[index];
        if (!isalnum(ch) && ch != '_' && ch != '-' && ch != '.') {
            return false;
        }
    }
    return true;
}

bool parse_add(char **args, int nargs, AddValues *out) {
    long long ident = 0;
    long long priority = 0;
    long long start = 0;
    long long duration = 0;
    if (nargs != 5 && nargs != 6) {
        return false;
    }
    if (!parse_long(args[0], 1, 1000000000LL, &ident)) {
        return false;
    }
    if (!parse_long(args[2], 1, 5, &priority)) {
        return false;
    }
    if (!parse_long(args[3], 0, 10000, &start)) {
        return false;
    }
    if (!parse_long(args[4], 1, 1440, &duration)) {
        return false;
    }
    if (!valid_word(args[1], 32)) {
        return false;
    }
    const char *tag = nargs == 6 ? args[5] : "general";
    if (!valid_word(tag, 32)) {
        return false;
    }
    out->ident = ident;
    strncpy(out->title, args[1], 32);
    out->title[32] = '\0';
    out->priority = (int)priority;
    out->start = (int)start;
    out->duration = (int)duration;
    strncpy(out->tag, tag, 32);
    out->tag[32] = '\0';
    return true;
}

bool parse_update(char **args, int nargs, UpdateValues *out) {
    long long ident = 0;
    long long priority = 0;
    long long start = 0;
    long long duration = 0;
    if (nargs != 4) {
        return false;
    }
    if (!parse_long(args[0], 1, 1000000000LL, &ident)) {
        return false;
    }
    if (!parse_long(args[1], 1, 5, &priority)) {
        return false;
    }
    if (!parse_long(args[2], 0, 10000, &start)) {
        return false;
    }
    if (!parse_long(args[3], 1, 1440, &duration)) {
        return false;
    }
    out->ident = ident;
    out->priority = (int)priority;
    out->start = (int)start;
    out->duration = (int)duration;
    return true;
}

bool parse_window(char **args, int nargs, long long *begin, long long *end) {
    if (nargs != 2) {
        return false;
    }
    if (!parse_long(args[0], 0, 1000000000LL, begin)) {
        return false;
    }
    if (!parse_long(args[1], 0, 1000000000LL, end)) {
        return false;
    }
    return *begin <= *end;
}
