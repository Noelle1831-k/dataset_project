#include "app.h"

size_t tokenize(const char *line, ArgList *out) {
    out->count = 0;
    const char *cursor = line;
    while (*cursor != '\0') {
        while (*cursor == ' ' || *cursor == '\t' || *cursor == '\r' ||
               *cursor == '\n') {
            cursor += 1;
        }
        if (*cursor == '\0') {
            break;
        }
        if (out->count >= MAX_TOKENS) {
            break;
        }
        size_t len = 0;
        while (*cursor != '\0' && *cursor != ' ' && *cursor != '\t' &&
               *cursor != '\r' && *cursor != '\n') {
            if (len < TOKEN_BUF - 1) {
                out->items[out->count][len] = *cursor;
                len += 1;
            }
            cursor += 1;
        }
        out->items[out->count][len] = '\0';
        out->count += 1;
    }
    return out->count;
}

bool parse_int(const char *text, long long *out) {
    if (text == NULL || text[0] == '\0') {
        return false;
    }
    size_t start = 0;
    bool negative = false;
    if (text[0] == '+' || text[0] == '-') {
        negative = text[0] == '-';
        start = 1;
    }
    if (text[start] == '\0') {
        return false;
    }
    long long value = 0;
    size_t i = start;
    while (text[i] != '\0') {
        char ch = text[i];
        if (ch < '0' || ch > '9') {
            return false;
        }
        if (value > 100000000000000000LL) {
            value = 100000000000000000LL;
            i += 1;
            continue;
        }
        value = value * 10 + (long long)(ch - '0');
        i += 1;
    }
    *out = negative ? -value : value;
    return true;
}

bool valid_id(const char *text) {
    size_t len = strlen(text);
    if (len == 0 || len > MAX_ID) {
        return false;
    }
    size_t i = 0;
    while (text[i] != '\0') {
        char ch = text[i];
        bool digit = ch >= '0' && ch <= '9';
        bool upper = ch >= 'A' && ch <= 'Z';
        bool lower = ch >= 'a' && ch <= 'z';
        if (!digit && !upper && !lower && ch != '_') {
            return false;
        }
        i += 1;
    }
    return true;
}

bool valid_class(const char *text) {
    if (strcmp(text, "stock") == 0 || strcmp(text, "rally") == 0 ||
        strcmp(text, "formula") == 0) {
        return true;
    }
    return false;
}

bool valid_feat(const char *text) {
    if (strcmp(text, "nitro") == 0 || strcmp(text, "drift") == 0 ||
        strcmp(text, "slipstream") == 0) {
        return true;
    }
    return false;
}

bool in_range(long long value, long long low, long long high) {
    if (value < low) {
        return false;
    }
    if (value > high) {
        return false;
    }
    return true;
}

void upper_copy(char *dst, const char *src) {
    size_t i = 0;
    while (src[i] != '\0') {
        char ch = src[i];
        if (ch >= 'a' && ch <= 'z') {
            dst[i] = (char)(ch - 32);
        } else {
            dst[i] = ch;
        }
        i += 1;
    }
    dst[i] = '\0';
}

void outcome_error(Outcome *out, const char *code) {
    snprintf(out->text, sizeof(out->text), "ERR %s", code);
    out->has_record = false;
    memset(&out->record, 0, sizeof(Record));
}
