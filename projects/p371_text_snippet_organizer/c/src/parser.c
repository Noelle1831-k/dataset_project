#include "app.h"

#include <ctype.h>

void tokenize_line(const char *line, Tokens *out) {
    int len = (int)strlen(line);
    int i = 0;
    out->count = 0;
    while (i < len) {
        while (i < len && isspace((unsigned char)line[i])) {
            i++;
        }
        if (i >= len) {
            break;
        }
        int start = i;
        while (i < len && !isspace((unsigned char)line[i])) {
            i++;
        }
        int span = i - start;
        if (span > MAX_TOKEN - 1) {
            span = MAX_TOKEN - 1;
        }
        if (out->count < MAX_TOKENS) {
            memcpy(out->words[out->count], line + start, (size_t)span);
            out->words[out->count][span] = '\0';
            out->count++;
        }
    }
}

bool parse_int(const char *text, int *out) {
    size_t len = strlen(text);
    if (len == 0 || len > 9) {
        return false;
    }
    size_t start = 0;
    if (text[0] == '+' || text[0] == '-') {
        start = 1;
        if (len == 1) {
            return false;
        }
    }
    for (size_t i = start; i < len; i++) {
        if (text[i] < '0' || text[i] > '9') {
            return false;
        }
    }
    long long value = 0;
    for (size_t i = start; i < len; i++) {
        value = value * 10 + (text[i] - '0');
    }
    if (start == 1 && text[0] == '-') {
        value = -value;
    }
    if (value > INT_LIMIT || value < -INT_LIMIT) {
        return false;
    }
    *out = (int)value;
    return true;
}

static bool check_name(const char *text, int max_len) {
    size_t len = strlen(text);
    if (len == 0 || (int)len > max_len) {
        return false;
    }
    for (size_t i = 0; i < len; i++) {
        char ch = text[i];
        if (ch >= 'a' && ch <= 'z') {
            continue;
        }
        if (ch >= '0' && ch <= '9') {
            continue;
        }
        if (ch == '_' || ch == '-') {
            continue;
        }
        return false;
    }
    return true;
}

bool valid_id(const char *text) {
    return check_name(text, MAX_ID_LEN);
}

bool valid_tag(const char *text) {
    return check_name(text, MAX_TAG_LEN);
}

bool valid_lang(const char *text) {
    size_t len = strlen(text);
    if (len < 2 || (int)len > MAX_LANG_LEN) {
        return false;
    }
    for (size_t i = 0; i < len; i++) {
        if (text[i] < 'a' || text[i] > 'z') {
            return false;
        }
    }
    return true;
}

bool valid_text(const char *text, int max_len) {
    size_t len = strlen(text);
    if (len == 0 || (int)len > max_len) {
        return false;
    }
    for (size_t i = 0; i < len; i++) {
        int code = (int)text[i];
        if (code < 32 || code > 126) {
            return false;
        }
    }
    return true;
}

bool in_range(int value, int low, int high) {
    return value >= low && value <= high;
}

int join_words(const Tokens *args, int start, char *out, int cap) {
    int total = 0;
    int used = 0;
    out[0] = '\0';
    for (int i = start; i < args->count; i++) {
        const char *word = args->words[i];
        int wlen = (int)strlen(word);
        if (i > start) {
            total += 1;
            if (used + 1 < cap) {
                out[used] = ' ';
                used++;
            }
        }
        total += wlen;
        for (int k = 0; k < wlen; k++) {
            if (used + 1 < cap) {
                out[used] = word[k];
                used++;
            }
        }
    }
    out[used] = '\0';
    return total;
}
