/* Line tokenizer and strict scalar parsers for the CuisineConnect engine. */

#include "app.h"

char g_err[CODE_CAP] = "";

void err_reset(void) {
    g_err[0] = '\0';
}

void err_set(const char *code) {
    if (g_err[0] == '\0') {
        copy_str(g_err, code, CODE_CAP);
    }
}

int err_active(void) {
    return g_err[0] != '\0';
}

void copy_str(char *dst, const char *src, int cap) {
    int i = 0;
    if (cap <= 0) {
        return;
    }
    while (src[i] != '\0' && i < cap - 1) {
        dst[i] = src[i];
        i += 1;
    }
    dst[i] = '\0';
}

int tokenize(char *line, char **tokens, int cap) {
    int count = 0;
    int i = 0;
    int len = (int)strlen(line);
    while (i < len && count < cap) {
        while (i < len) {
            char ch = line[i];
            if (ch != ' ' && ch != '\t' && ch != '\r' && ch != '\n') {
                break;
            }
            line[i] = '\0';
            i += 1;
        }
        if (i >= len) {
            break;
        }
        tokens[count] = &line[i];
        count += 1;
        while (i < len) {
            char ch = line[i];
            if (ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n') {
                break;
            }
            i += 1;
        }
    }
    return count;
}

int parse_int(const char *tok, int *out) {
    int start = 0;
    int neg = 0;
    long long value = 0;
    int len = (int)strlen(tok);
    if (len == 0) {
        err_set("SYNTAX");
        return -1;
    }
    if (tok[0] == '-' || tok[0] == '+') {
        neg = tok[0] == '-';
        start = 1;
    }
    if (start >= len) {
        err_set("SYNTAX");
        return -1;
    }
    while (start < len) {
        if (tok[start] < '0' || tok[start] > '9') {
            err_set("SYNTAX");
            return -1;
        }
        value = value * 10 + (tok[start] - '0');
        if (value > 4000000000LL) {
            err_set("ARG");
            return -1;
        }
        start += 1;
    }
    *out = (int)value;
    if (neg) {
        *out = -(*out);
    }
    return 0;
}

int parse_bounded(const char *tok, int low, int high, int *out) {
    int value = 0;
    if (parse_int(tok, &value) != 0) {
        return -1;
    }
    if (value < low || value > high) {
        err_set("ARG");
        return -1;
    }
    *out = value;
    return 0;
}

int parse_pair(const char *tok, int *dish_id, int *qty) {
    char left[16];
    char right[16];
    int colons = 0;
    int split = -1;
    int i = 0;
    int len = (int)strlen(tok);
    while (i < len) {
        if (tok[i] == ':') {
            colons += 1;
            split = i;
        }
        i += 1;
    }
    if (colons != 1) {
        err_set("SYNTAX");
        return -1;
    }
    if (split >= 16 || len - split - 1 >= 16) {
        err_set("ARG");
        return -1;
    }
    for (i = 0; i < split; i += 1) {
        left[i] = tok[i];
    }
    left[split] = '\0';
    for (i = split + 1; i < len; i += 1) {
        right[i - split - 1] = tok[i];
    }
    right[len - split - 1] = '\0';
    if (parse_bounded(left, 1, 99999, dish_id) != 0) {
        return -1;
    }
    if (parse_bounded(right, 1, 50, qty) != 0) {
        return -1;
    }
    return 0;
}

int parse_slot(const char *tok, int *out) {
    int value = 0;
    if (parse_int(tok, &value) != 0) {
        return -1;
    }
    if (value == -1) {
        *out = value;
        return 0;
    }
    if (value < 0 || value > 1425) {
        err_set("ARG");
        return -1;
    }
    if (value % 15 != 0) {
        err_set("ARG");
        return -1;
    }
    *out = value;
    return 0;
}

int parse_name(const char *tok, char *dst, int cap) {
    int len = (int)strlen(tok);
    int i = 0;
    if (len == 0 || len > 24 || len >= cap) {
        err_set("ARG");
        return -1;
    }
    while (i < len) {
        if (tok[i] < '!' || tok[i] > '~') {
            err_set("ARG");
            return -1;
        }
        i += 1;
    }
    copy_str(dst, tok, cap);
    return 0;
}

int check_enum(const char *tok, const char *const *allowed, int count) {
    int i = 0;
    while (i < count) {
        if (strcmp(tok, allowed[i]) == 0) {
            return 0;
        }
        i += 1;
    }
    err_set("ARG");
    return -1;
}

int parse_status_filter(const char *tok, char *dst, int cap) {
    static const char *const statuses[4] = {"NEW", "CUSTOMIZED", "SCHEDULED", "CANCELED"};
    if (strcmp(tok, "ALL") == 0) {
        copy_str(dst, tok, cap);
        return 0;
    }
    if (check_enum(tok, statuses, 4) != 0) {
        return -1;
    }
    copy_str(dst, tok, cap);
    return 0;
}
