#include "app.h"

const char *const SPORTS[5] = {"RUN", "CYCLE", "STRENGTH", "SWIM", "HIIT"};
const char *const GOALS[4] = {"CUT", "BULK", "ENDURANCE", "RECOVERY"};
const char *const TYPES[3] = {"STRENGTH", "CARDIO", "MOBILITY"};

int split_line(const char *line, char tokens[][TOKEN_MAX], int max_tokens) {
    int count = 0;
    const char *cursor = line;
    while (*cursor != '\0') {
        while (*cursor != '\0' && isspace((unsigned char)*cursor)) {
            cursor += 1;
        }
        if (*cursor == '\0') {
            break;
        }
        if (count >= max_tokens) {
            return count;
        }
        int length = 0;
        while (*cursor != '\0' && !isspace((unsigned char)*cursor)) {
            if (length < TOKEN_MAX - 1) {
                tokens[count][length] = *cursor;
                length += 1;
            }
            cursor += 1;
        }
        tokens[count][length] = '\0';
        count += 1;
    }
    return count;
}

int parse_int(const char *token, long *out) {
    if (token == NULL || *token == '\0') {
        return 0;
    }
    const char *cursor = token;
    int negative = 0;
    if (*cursor == '+' || *cursor == '-') {
        negative = *cursor == '-';
        cursor += 1;
    }
    if (*cursor == '\0') {
        return 0;
    }
    long value = 0;
    int any = 0;
    while (*cursor != '\0') {
        if (*cursor < '0' || *cursor > '9') {
            return 0;
        }
        if (value < 1000000000L) {
            value = value * 10 + (*cursor - '0');
        }
        any = 1;
        cursor += 1;
    }
    if (!any) {
        return 0;
    }
    *out = negative ? -value : value;
    return 1;
}

int in_range(const char *token, int low, int high, int *out) {
    long value = 0;
    if (!parse_int(token, &value)) {
        return 0;
    }
    if (value < low || value > high) {
        return 0;
    }
    *out = (int)value;
    return 1;
}

int parse_id(const char *token, char *out) {
    if (token == NULL) {
        return 0;
    }
    size_t length = strlen(token);
    if (length < 1 || length > 16) {
        return 0;
    }
    for (size_t index = 0; index < length; index += 1) {
        char ch = token[index];
        int upper = ch >= 'A' && ch <= 'Z';
        int digit = ch >= '0' && ch <= '9';
        if (!upper && !digit && ch != '_' && ch != '-') {
            return 0;
        }
    }
    copy_text(out, ID_MAX, token);
    return 1;
}

int parse_choice(const char *token, const char *const *choices, int count,
                 char *out) {
    for (int index = 0; index < count; index += 1) {
        if (strcmp(token, choices[index]) == 0) {
            copy_text(out, KIND_MAX, token);
            return 1;
        }
    }
    return 0;
}

void copy_text(char *dst, size_t cap, const char *src) {
    if (cap == 0) {
        return;
    }
    snprintf(dst, cap, "%s", src);
}

void parse_query_mode(char tokens[][TOKEN_MAX], int count, QuerySpec *spec) {
    memset(spec, 0, sizeof(*spec));
    if (count < 2) {
        copy_text(spec->error, sizeof(spec->error), "SYNTAX");
        return;
    }
    copy_text(spec->mode, sizeof(spec->mode), tokens[1]);
    if (strcmp(spec->mode, "LIST") == 0) {
        if (count == 2) {
            return;
        }
        if (count == 3) {
            if (!parse_choice(tokens[2], TYPES, 3, spec->type)) {
                copy_text(spec->error, sizeof(spec->error), "BAD_TYPE");
                return;
            }
            spec->has_type = 1;
            return;
        }
        copy_text(spec->error, sizeof(spec->error), "SYNTAX");
        return;
    }
    if (strcmp(spec->mode, "TOP") == 0) {
        if (count != 3) {
            copy_text(spec->error, sizeof(spec->error), "SYNTAX");
        }
        return;
    }
    if (strcmp(spec->mode, "STATS") == 0 ||
        strcmp(spec->mode, "TIPS") == 0) {
        if (count != 2) {
            copy_text(spec->error, sizeof(spec->error), "SYNTAX");
        }
        return;
    }
    copy_text(spec->error, sizeof(spec->error), "BAD_QUERY");
}
