#include "app.h"

static int is_space_char(char ch) {
    if (ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n') {
        return 1;
    }
    return 0;
}

int tokenize(char *line, char **tokens, int max) {
    int count = 0;
    size_t i = 0;
    size_t n = strlen(line);
    while (i < n) {
        while (i < n && is_space_char(line[i])) {
            i += 1;
        }
        if (i >= n) {
            break;
        }
        if (count >= max) {
            break;
        }
        tokens[count] = &line[i];
        count += 1;
        while (i < n && !is_space_char(line[i])) {
            i += 1;
        }
        if (i < n) {
            line[i] = '\0';
            i += 1;
        }
    }
    return count;
}

int is_ident(const char *text) {
    size_t n = strlen(text);
    if (n == 0 || n > 16) {
        return 0;
    }
    for (size_t i = 0; i < n; i += 1) {
        char ch = text[i];
        int lower = ch >= 'a' && ch <= 'z';
        int upper = ch >= 'A' && ch <= 'Z';
        int digit = ch >= '0' && ch <= '9';
        if (!lower && !upper && !digit && ch != '_') {
            return 0;
        }
    }
    return 1;
}

int parse_uint(const char *text, long lo, long hi, int *out) {
    size_t n = strlen(text);
    if (n == 0 || n > 12) {
        return 0;
    }
    long long value = 0;
    for (size_t i = 0; i < n; i += 1) {
        char ch = text[i];
        if (ch < '0' || ch > '9') {
            return 0;
        }
        value = value * 10 + (long long)(ch - '0');
        if (value > 2147483647LL) {
            return 0;
        }
    }
    if (value < lo || value > hi) {
        return 0;
    }
    *out = (int)value;
    return 1;
}

int parse_dur(const char *text, int *out) {
    return parse_uint(text, 1, 600000, out);
}

int parse_tier(const char *text, int *out) {
    return parse_uint(text, 0, 4, out);
}

int parse_trans(const char *text, int *out) {
    return parse_uint(text, 0, 3, out);
}

const char *parse_record(char **fields, int nfields, Clip *out) {
    int dur = 0;
    int tier = 0;
    int trans = 0;
    if (nfields < 5) {
        return "ARGS";
    }
    if (!is_ident(fields[0]) || !is_ident(fields[1])) {
        return "NUM";
    }
    if (!parse_dur(fields[2], &dur)) {
        return "NUM";
    }
    if (!parse_tier(fields[3], &tier)) {
        return "NUM";
    }
    if (!parse_trans(fields[4], &trans)) {
        return "NUM";
    }
    snprintf(out->id, MAX_ID, "%s", fields[0]);
    snprintf(out->src, MAX_ID, "%s", fields[1]);
    out->dur = dur;
    out->tier = tier;
    out->trans = trans;
    return NULL;
}

const char *parse_slice_args(char **args, int argc, int *start, int *count) {
    if (argc == 0) {
        *start = 0;
        *count = -1;
        return NULL;
    }
    if (argc != 2) {
        return "ARGS";
    }
    int a = 0;
    int b = 0;
    if (!parse_uint(args[0], 0, 2147483647L, &a)) {
        return "NUM";
    }
    if (!parse_uint(args[1], 0, 2147483647L, &b)) {
        return "NUM";
    }
    *start = a;
    *count = b;
    return NULL;
}

void set_err(char *out, const char *code) {
    snprintf(out, OUT_SIZE, "ERR %s", code);
}

void set_ok(char *out, const char *text) {
    snprintf(out, OUT_SIZE, "OK %s", text);
}
