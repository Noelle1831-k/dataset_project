#include "app.h"

int is_alnum(char ch) {
    int code = (int)ch;
    return (code >= '0' && code <= '9') || (code >= 'A' && code <= 'Z') ||
           (code >= 'a' && code <= 'z');
}

int is_valid_id(const char *text) {
    size_t length = strlen(text);
    if (length < 1 || length > (size_t)ID_LEN) {
        return 0;
    }
    for (size_t index = 0; index < length; index += 1) {
        char ch = text[index];
        if (!(is_alnum(ch) || ch == '_')) {
            return 0;
        }
    }
    return 1;
}

int is_valid_token(const char *text) {
    size_t length = strlen(text);
    if (length < 1 || length > (size_t)TOKEN_LEN) {
        return 0;
    }
    for (size_t index = 0; index < length; index += 1) {
        if (!(is_alnum(text[index]) || text[index] == '_')) {
            return 0;
        }
    }
    return 1;
}

int parse_uint(const char *text, long long *out) {
    size_t length = strlen(text);
    if (length < 1 || length > 6) {
        return 0;
    }
    long long value = 0;
    for (size_t index = 0; index < length; index += 1) {
        char ch = text[index];
        if (ch < '0' || ch > '9') {
            return 0;
        }
        value = value * 10 + (long long)(ch - '0');
    }
    *out = value;
    return 1;
}

const char *parse_metric(const char *text) {
    if (strcmp(text, "jaccard") == 0) {
        return "jaccard";
    }
    if (strcmp(text, "cosine") == 0) {
        return "cosine";
    }
    if (strcmp(text, "dice") == 0) {
        return "dice";
    }
    return NULL;
}

int valid_tokens(char (*tokens)[WORD_LEN + 1], int count) {
    if (count < 1 || count > MAX_ADD) {
        return 0;
    }
    for (int index = 0; index < count; index += 1) {
        if (!is_valid_token(tokens[index])) {
            return 0;
        }
    }
    return 1;
}

int split_line(const char *line, char (*words)[WORD_LEN + 1], int max_words) {
    int count = 0;
    size_t index = 0;
    size_t length = strlen(line);
    while (index < length && count < max_words) {
        while (index < length && isspace((unsigned char)line[index])) {
            index += 1;
        }
        if (index >= length) {
            break;
        }
        size_t start = index;
        while (index < length && !isspace((unsigned char)line[index])) {
            index += 1;
        }
        size_t span = index - start;
        if (span > (size_t)WORD_LEN) {
            span = (size_t)WORD_LEN;
        }
        memcpy(words[count], line + start, span);
        words[count][span] = '\0';
        count += 1;
    }
    return count;
}
