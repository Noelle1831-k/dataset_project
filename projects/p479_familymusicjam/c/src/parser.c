#include "app.h"

static int is_space_char(char ch) {
    if (ch == ' ' || ch == '\t' || ch == '\n') {
        return 1;
    }
    if (ch == '\r' || ch == '\v' || ch == '\f') {
        return 1;
    }
    return 0;
}

int split_tokens(char *line, char *tokens[], int max_tokens) {
    int count = 0;
    int pos = 0;
    int len = (int)strlen(line);
    while (pos < len) {
        while (pos < len && is_space_char(line[pos])) {
            pos++;
        }
        if (pos >= len) {
            break;
        }
        if (count >= max_tokens) {
            return -1;
        }
        tokens[count] = &line[pos];
        count++;
        while (pos < len && !is_space_char(line[pos])) {
            pos++;
        }
        if (pos < len) {
            line[pos] = '\0';
            pos++;
        }
    }
    return count;
}

void to_lower_copy(const char *src, char *dst, size_t cap) {
    size_t i = 0;
    while (src[i] != '\0' && i + 1 < cap) {
        char ch = src[i];
        if (ch >= 'A' && ch <= 'Z') {
            dst[i] = (char)(ch - 'A' + 'a');
        } else {
            dst[i] = ch;
        }
        i++;
    }
    dst[i] = '\0';
}

void to_upper_copy(const char *src, char *dst, size_t cap) {
    size_t i = 0;
    while (src[i] != '\0' && i + 1 < cap) {
        char ch = src[i];
        if (ch >= 'a' && ch <= 'z') {
            dst[i] = (char)(ch - 'a' + 'A');
        } else {
            dst[i] = ch;
        }
        i++;
    }
    dst[i] = '\0';
}

int is_int_token(const char *tok) {
    int len = (int)strlen(tok);
    int pos = 0;
    int i = 0;
    if (len == 0 || len > 9) {
        return 0;
    }
    if (tok[0] == '-') {
        pos = 1;
    }
    if (pos >= len) {
        return 0;
    }
    for (i = pos; i < len; i++) {
        if (tok[i] < '0' || tok[i] > '9') {
            return 0;
        }
    }
    return 1;
}

int parse_integer(const char *tok, long *out) {
    long value = 0;
    int pos = 0;
    int negative = 0;
    int i = 0;
    if (!is_int_token(tok)) {
        return 0;
    }
    if (tok[0] == '-') {
        negative = 1;
        pos = 1;
    }
    for (i = pos; tok[i] != '\0'; i++) {
        value = value * 10 + (long)(tok[i] - '0');
    }
    *out = negative ? -value : value;
    return 1;
}

int parse_bounded(const char *tok, int low, int high, int *out) {
    long value = 0;
    if (!parse_integer(tok, &value)) {
        return 0;
    }
    if (value < (long)low || value > (long)high) {
        return 0;
    }
    *out = (int)value;
    return 1;
}

int is_instrument(const char *tok) {
    char key[MAX_INSTRUMENT_LEN + 1];
    to_lower_copy(tok, key, sizeof(key));
    if (strcmp(key, "piano") == 0 || strcmp(key, "drums") == 0) {
        return 1;
    }
    if (strcmp(key, "guitar") == 0 || strcmp(key, "bass") == 0) {
        return 1;
    }
    if (strcmp(key, "flute") == 0 || strcmp(key, "strings") == 0) {
        return 1;
    }
    return 0;
}

int is_field(const char *field) {
    if (strcmp(field, "instrument") == 0 || strcmp(field, "tempo") == 0) {
        return 1;
    }
    if (strcmp(field, "start") == 0 || strcmp(field, "duration") == 0) {
        return 1;
    }
    if (strcmp(field, "volume") == 0 || strcmp(field, "muted") == 0) {
        return 1;
    }
    return 0;
}

int valid_id(const char *tok) {
    int len = (int)strlen(tok);
    int i = 0;
    if (len < 1 || len > MAX_ID_LEN) {
        return 0;
    }
    if (!((tok[0] >= 'a' && tok[0] <= 'z') || (tok[0] >= 'A' && tok[0] <= 'Z'))) {
        return 0;
    }
    for (i = 1; i < len; i++) {
        char ch = tok[i];
        if ((ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z')) {
            continue;
        }
        if (ch >= '0' && ch <= '9') {
            continue;
        }
        if (ch == '_' || ch == '-') {
            continue;
        }
        return 0;
    }
    return 1;
}
