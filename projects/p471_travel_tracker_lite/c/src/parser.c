#include "app.h"

/* Tokenizer and strict scalar scanners for the travel line protocol. */

static bool is_alnum(char ch) {
    if (ch >= 'a' && ch <= 'z') {
        return true;
    }
    if (ch >= 'A' && ch <= 'Z') {
        return true;
    }
    if (ch >= '0' && ch <= '9') {
        return true;
    }
    return ch == '_';
}

int tokenize(const char *line, char tokens[][MAX_TOKEN], int max_tokens) {
    int count = 0;
    size_t pos = 0;
    size_t len = strlen(line);
    while (pos < len) {
        while (pos < len && isspace((unsigned char)line[pos])) {
            pos += 1;
        }
        if (pos >= len) {
            break;
        }
        size_t begin = pos;
        while (pos < len && !isspace((unsigned char)line[pos])) {
            pos += 1;
        }
        if (count >= max_tokens) {
            break;
        }
        size_t span = pos - begin;
        if (span >= MAX_TOKEN) {
            span = MAX_TOKEN - 1;
        }
        memcpy(tokens[count], line + begin, span);
        tokens[count][span] = '\0';
        count += 1;
    }
    return count;
}

bool valid_token(const char *text, int limit) {
    size_t len = strlen(text);
    if (len < 1 || len > (size_t)limit) {
        return false;
    }
    for (size_t i = 0; i < len; i += 1) {
        if (!is_alnum(text[i])) {
            return false;
        }
    }
    return true;
}

bool parse_int(const char *text, long long *out) {
    size_t len = strlen(text);
    if (len == 0) {
        return false;
    }
    size_t pos = 0;
    long long sign = 1;
    if (text[0] == '-') {
        sign = -1;
        pos = 1;
    } else if (text[0] == '+') {
        pos = 1;
    }
    if (pos >= len) {
        return false;
    }
    long long value = 0;
    while (pos < len) {
        char ch = text[pos];
        if (ch < '0' || ch > '9') {
            return false;
        }
        value = value * 10 + (ch - '0');
        if (value > 1000000000LL) {
            return false;
        }
        pos += 1;
    }
    *out = sign * value;
    return true;
}

bool parse_bounded(const char *text, long long low, long long high, long long *out) {
    long long value = 0;
    if (!parse_int(text, &value)) {
        return false;
    }
    if (value < low || value > high) {
        return false;
    }
    *out = value;
    return true;
}

int parse_activities(const char *text, char acts[MAX_ACTS][ACT_MAX + 1], bool *ok) {
    int count = 0;
    *ok = false;
    if (strcmp(text, "-") == 0) {
        *ok = true;
        return 0;
    }
    const char *cursor = text;
    while (true) {
        const char *comma = strchr(cursor, ',');
        size_t span = comma == NULL ? strlen(cursor) : (size_t)(comma - cursor);
        if (count >= MAX_ACTS) {
            return count;
        }
        if (span >= (size_t)(ACT_MAX + 1)) {
            return count;
        }
        char part[ACT_MAX + 1];
        memcpy(part, cursor, span);
        part[span] = '\0';
        if (!valid_token(part, ACT_MAX)) {
            return count;
        }
        for (int i = 0; i < count; i += 1) {
            if (strcmp(acts[i], part) == 0) {
                return count;
            }
        }
        strcpy(acts[count], part);
        count += 1;
        if (comma == NULL) {
            break;
        }
        cursor = comma + 1;
    }
    *ok = true;
    return count;
}
