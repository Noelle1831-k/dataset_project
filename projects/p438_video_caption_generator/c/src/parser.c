/* Line tokenizer plus integer, identifier and caption-text validation. */

#include "app.h"
#include <ctype.h>

int tokenize(const char *line, char tokens[][MAX_TOKEN], int max_tokens) {
    int count = 0;
    const char *pos = line;
    while (*pos != '\0' && count < max_tokens) {
        while (*pos != '\0' && isspace((unsigned char)*pos)) {
            pos += 1;
        }
        if (*pos == '\0') {
            break;
        }
        int length = 0;
        while (*pos != '\0' && !isspace((unsigned char)*pos)) {
            if (length < MAX_TOKEN - 1) {
                tokens[count][length] = *pos;
                length += 1;
            }
            pos += 1;
        }
        tokens[count][length] = '\0';
        count += 1;
    }
    return count;
}

int parse_int(const char *tok, long long *out) {
    if (tok == NULL || tok[0] == '\0') {
        return 0;
    }
    size_t pos = 0;
    long long sign = 1;
    if (tok[0] == '-') {
        sign = -1;
        pos = 1;
    } else if (tok[0] == '+') {
        pos = 1;
    }
    if (tok[pos] == '\0') {
        return 0;
    }
    long long value = 0;
    while (tok[pos] != '\0') {
        char ch = tok[pos];
        if (ch < '0' || ch > '9') {
            return 0;
        }
        value = value * 10 + (ch - '0');
        if (value > INT_LIMIT) {
            return 0;
        }
        pos += 1;
    }
    *out = sign * value;
    return 1;
}

int parse_ranged(const char *tok, long long lo, long long hi, long long *out) {
    long long value = 0;
    if (!parse_int(tok, &value)) {
        return 0;
    }
    if (value < lo || value > hi) {
        return 0;
    }
    *out = value;
    return 1;
}

int valid_id(const char *tok) {
    if (tok == NULL) {
        return 0;
    }
    size_t length = strlen(tok);
    if (length == 0 || length > ID_MAX) {
        return 0;
    }
    char first = tok[0];
    int first_ok = (first >= 'A' && first <= 'Z') ||
                   (first >= 'a' && first <= 'z') ||
                   (first >= '0' && first <= '9');
    if (!first_ok) {
        return 0;
    }
    for (size_t i = 1; i < length; i += 1) {
        char ch = tok[i];
        int tail_ok = (ch >= 'A' && ch <= 'Z') ||
                      (ch >= 'a' && ch <= 'z') ||
                      (ch >= '0' && ch <= '9') || ch == '_';
        if (!tail_ok) {
            return 0;
        }
    }
    return 1;
}

int valid_lang(const char *tok) {
    if (tok == NULL) {
        return 0;
    }
    size_t length = strlen(tok);
    if (length < LANG_MIN || length > LANG_MAX) {
        return 0;
    }
    for (size_t i = 0; i < length; i += 1) {
        if (tok[i] < 'a' || tok[i] > 'z') {
            return 0;
        }
    }
    return 1;
}

int valid_word(const char *tok) {
    if (tok == NULL) {
        return 0;
    }
    size_t length = strlen(tok);
    if (length == 0 || length > 24) {
        return 0;
    }
    for (size_t i = 0; i < length; i += 1) {
        char ch = tok[i];
        int word_ok = (ch >= 'A' && ch <= 'Z') ||
                      (ch >= 'a' && ch <= 'z') ||
                      (ch >= '0' && ch <= '9') || ch == '\'';
        if (!word_ok) {
            return 0;
        }
    }
    return 1;
}

int parse_words(char tokens[][MAX_TOKEN], int from, int count, char *out) {
    if (from < 0 || from >= count || out == NULL) {
        return 0;
    }
    int words = count - from;
    if (words > WORD_MAX) {
        return 0;
    }
    long long written = 0;
    out[0] = '\0';
    for (int i = from; i < count; i += 1) {
        if (!valid_word(tokens[i])) {
            return 0;
        }
        long long length = (long long)strlen(tokens[i]);
        long long extra = length + (written > 0 ? 1 : 0);
        if (written + extra > TEXT_MAX) {
            return 0;
        }
        if (written > 0) {
            out[written] = ' ';
            written += 1;
        }
        memcpy(out + written, tokens[i], (size_t)length);
        written += length;
        out[written] = '\0';
    }
    return 1;
}

int parse_selector(const char *tok, char *out) {
    if (tok == NULL || out == NULL) {
        return 0;
    }
    if (strcmp(tok, "*") == 0) {
        strcpy(out, "*");
        return 1;
    }
    if (valid_lang(tok)) {
        strcpy(out, tok);
        return 1;
    }
    return 0;
}
