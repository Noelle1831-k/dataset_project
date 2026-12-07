#include "app.h"

static int is_space_char(char ch) {
    if (ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n') {
        return 1;
    }
    return 0;
}

int split_tokens(char *line, char **tokens, int max_tokens) {
    int len = (int)strlen(line);
    int pos = 0;
    int count = 0;
    while (pos < len) {
        while (pos < len && is_space_char(line[pos])) {
            line[pos] = '\0';
            pos += 1;
        }
        if (pos >= len) {
            break;
        }
        if (count >= max_tokens) {
            break;
        }
        tokens[count] = &line[pos];
        count += 1;
        while (pos < len && !is_space_char(line[pos])) {
            pos += 1;
        }
    }
    return count;
}

int is_digits(const char *text) {
    int i = 0;
    if (text[0] == '\0') {
        return 0;
    }
    while (text[i] != '\0') {
        if (text[i] < '0' || text[i] > '9') {
            return 0;
        }
        i += 1;
    }
    return 1;
}

int parse_int_token(const char *token, long long *out) {
    long long sign = 1;
    long long value = 0;
    int start = 0;
    int i = 0;
    if (token[0] == '\0') {
        return 0;
    }
    if (token[0] == '-' || token[0] == '+') {
        if (token[0] == '-') {
            sign = -1;
        }
        start = 1;
    }
    if (!is_digits(token + start)) {
        return 0;
    }
    i = start;
    while (token[i] != '\0') {
        value = value * 10 + (token[i] - '0');
        if (value > 1000000000000000000LL) {
            return 0;
        }
        i += 1;
    }
    *out = sign * value;
    return 1;
}

int parse_pos_id(const char *token, int *out) {
    long long value = 0;
    if (!parse_int_token(token, &value)) {
        return 0;
    }
    if (value < 1 || value > 2147483647LL) {
        return 0;
    }
    *out = (int)value;
    return 1;
}

int valid_slug(const char *token, int maxlen) {
    int i = 0;
    int len = (int)strlen(token);
    if (len < 1 || len > maxlen) {
        return 0;
    }
    while (token[i] != '\0') {
        char ch = token[i];
        if (!(ch >= 'a' && ch <= 'z') && !(ch >= '0' && ch <= '9') && ch != '_' && ch != '-') {
            return 0;
        }
        i += 1;
    }
    return 1;
}

int severity_weight(const char *token) {
    if (strcmp(token, "low") == 0) {
        return 10;
    }
    if (strcmp(token, "med") == 0) {
        return 25;
    }
    if (strcmp(token, "high") == 0) {
        return 50;
    }
    if (strcmp(token, "crit") == 0) {
        return 100;
    }
    return -1;
}

const char *severity_name(int weight) {
    if (weight == 10) {
        return "low";
    }
    if (weight == 25) {
        return "med";
    }
    if (weight == 50) {
        return "high";
    }
    return "crit";
}

int parse_message(char **tokens, int ntokens, int start, char *out, int out_size) {
    int pos = 0;
    int i = 0;
    int j = 0;
    if (ntokens <= start) {
        return 0;
    }
    for (i = start; i < ntokens; i += 1) {
        if (i > start) {
            if (pos >= out_size - 1) {
                return 0;
            }
            out[pos] = ' ';
            pos += 1;
        }
        j = 0;
        while (tokens[i][j] != '\0') {
            if (pos >= out_size - 1) {
                return 0;
            }
            out[pos] = tokens[i][j];
            pos += 1;
            j += 1;
        }
    }
    out[pos] = '\0';
    if (pos < 1) {
        return 0;
    }
    for (i = 0; i < pos; i += 1) {
        if (out[i] < 32 || out[i] > 126) {
            return 0;
        }
    }
    return 1;
}

int valid_status(const char *token) {
    if (strcmp(token, "open") == 0 || strcmp(token, "resolved") == 0) {
        return 1;
    }
    return 0;
}

int valid_tag(const char *token) {
    return valid_slug(token, 16);
}
