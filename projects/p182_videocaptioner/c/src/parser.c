#include "app.h"

char *trim_line(char *text) {
    char *start = text;
    char *end = NULL;
    while (*start != '\0' && isspace((unsigned char)*start)) {
        start += 1;
    }
    end = start + strlen(start);
    while (end > start && isspace((unsigned char)end[-1])) {
        end -= 1;
    }
    *end = '\0';
    return start;
}

int split_tokens(char *text, char **out, int max) {
    int count = 0;
    char *p = text;
    while (*p != '\0') {
        while (*p != '\0' && isspace((unsigned char)*p)) {
            p += 1;
        }
        if (*p == '\0' || count >= max) {
            break;
        }
        out[count] = p;
        count += 1;
        while (*p != '\0' && !isspace((unsigned char)*p)) {
            p += 1;
        }
        if (*p != '\0') {
            *p = '\0';
            p += 1;
        }
    }
    return count;
}

int split_head(char *text, int count, char **out, int max) {
    int filled = 0;
    char *p = text;
    if (count < 1 || count > max) {
        return 0;
    }
    while (filled < count - 1) {
        while (*p != '\0' && isspace((unsigned char)*p)) {
            p += 1;
        }
        if (*p == '\0') {
            return 0;
        }
        out[filled] = p;
        filled += 1;
        while (*p != '\0' && !isspace((unsigned char)*p)) {
            p += 1;
        }
        if (*p != '\0') {
            *p = '\0';
            p += 1;
        }
    }
    while (*p != '\0' && isspace((unsigned char)*p)) {
        p += 1;
    }
    if (*p == '\0') {
        return 0;
    }
    out[filled] = p;
    filled += 1;
    return filled;
}

char *token_rest(char *text, int skip) {
    char *p = text;
    int seen = 0;
    while (seen < skip) {
        while (*p != '\0' && isspace((unsigned char)*p)) {
            p += 1;
        }
        if (*p == '\0') {
            return p;
        }
        while (*p != '\0' && !isspace((unsigned char)*p)) {
            p += 1;
        }
        seen += 1;
    }
    while (*p != '\0' && isspace((unsigned char)*p)) {
        p += 1;
    }
    return p;
}

int parse_int(const char *token, int *out) {
    const char *p = token;
    int sign = 1;
    long long value = 0;
    if (token == NULL || *token == '\0') {
        return 0;
    }
    if (*p == '+' || *p == '-') {
        if (*p == '-') {
            sign = -1;
        }
        p += 1;
    }
    if (*p == '\0') {
        return 0;
    }
    while (*p != '\0') {
        if (!isdigit((unsigned char)*p)) {
            return 0;
        }
        value = value * 10 + (*p - '0');
        if (value > INT_LIMIT) {
            return 0;
        }
        p += 1;
    }
    *out = (int)(value * sign);
    return 1;
}

int parse_name(const char *token, char *out) {
    size_t length = strlen(token);
    size_t index = 0;
    if (length == 0 || length > MAX_NAME) {
        return 0;
    }
    for (index = 0; index < length; index += 1) {
        char ch = token[index];
        if (!(isalnum((unsigned char)ch) || ch == '_')) {
            return 0;
        }
    }
    strcpy(out, token);
    return 1;
}

int parse_style_token(const char *token, char *out) {
    size_t length = strlen(token);
    size_t index = 0;
    if (length == 0 || length > MAX_NAME) {
        return 0;
    }
    for (index = 0; index < length; index += 1) {
        char ch = token[index];
        if (!(isalnum((unsigned char)ch) || ch == '_' || ch == '-')) {
            return 0;
        }
    }
    strcpy(out, token);
    return 1;
}

int parse_range(const char *a, const char *b, int limit, int *start, int *end) {
    int low = 0;
    int high = 0;
    if (!parse_int(a, &low) || !parse_int(b, &high)) {
        return 0;
    }
    if (low < 0 || high <= low || high > limit) {
        return 0;
    }
    *start = low;
    *end = high;
    return 1;
}

int parse_duration(const char *token, int *out) {
    int value = 0;
    if (!parse_int(token, &value)) {
        return 0;
    }
    if (value <= 0 || value > MAX_DURATION) {
        return 0;
    }
    *out = value;
    return 1;
}

int clean_text(const char *raw, char *out) {
    const char *p = raw;
    int length = 0;
    while (*p != '\0') {
        while (*p != '\0' && isspace((unsigned char)*p)) {
            p += 1;
        }
        if (*p == '\0') {
            break;
        }
        if (length > 0) {
            if (length >= MAX_TEXT) {
                return 0;
            }
            out[length] = ' ';
            length += 1;
        }
        while (*p != '\0' && !isspace((unsigned char)*p)) {
            if (length > MAX_TEXT) {
                return 0;
            }
            out[length] = *p;
            length += 1;
            p += 1;
        }
    }
    if (length == 0 || length > MAX_TEXT) {
        return 0;
    }
    out[length] = '\0';
    return 1;
}
