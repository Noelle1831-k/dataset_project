#include "app.h"

static int is_space_char(char ch) {
    if (ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n') {
        return 1;
    }
    if (ch == '\v' || ch == '\f') {
        return 1;
    }
    return 0;
}

int tokenize_line(const char *line, char tokens[][MAX_TOKEN_LEN], int max_tokens) {
    int count = 0;
    int index = 0;
    int size = (int)strlen(line);
    while (index < size && count < max_tokens) {
        while (index < size && is_space_char(line[index]) != 0) {
            index += 1;
        }
        if (index >= size) {
            break;
        }
        int start = index;
        while (index < size && is_space_char(line[index]) == 0) {
            index += 1;
        }
        int len = index - start;
        if (len > MAX_TOKEN_LEN - 1) {
            len = MAX_TOKEN_LEN - 1;
        }
        memcpy(tokens[count], line + start, (size_t)len);
        tokens[count][len] = '\0';
        count += 1;
    }
    return count;
}

int parse_uint(const char *token, int *out) {
    size_t len = strlen(token);
    if (len < 1 || len > 6) {
        return 0;
    }
    int total = 0;
    for (size_t index = 0; index < len; index += 1) {
        char ch = token[index];
        if (ch < '0' || ch > '9') {
            return 0;
        }
        total = total * 10 + (ch - '0');
    }
    *out = total;
    return 1;
}

int is_word(const char *token, int limit) {
    int size = (int)strlen(token);
    if (size < 1 || size > limit) {
        return 0;
    }
    for (int index = 0; index < size; index += 1) {
        char ch = token[index];
        int digit = ch >= '0' && ch <= '9';
        int upper = ch >= 'A' && ch <= 'Z';
        int lower = ch >= 'a' && ch <= 'z';
        int underscore = ch == '_';
        if (digit == 0 && upper == 0 && lower == 0 && underscore == 0) {
            return 0;
        }
    }
    return 1;
}

int is_field(const char *name) {
    static const char *fields[8] = {"name", "family", "tier", "hp", "atk", "def", "reward", "weakness"};
    for (int index = 0; index < 8; index += 1) {
        if (strcmp(name, fields[index]) == 0) {
            return 1;
        }
    }
    return 0;
}

int is_sort_mode(const char *mode) {
    static const char *modes[5] = {"threat", "reward", "tier", "name", "id"};
    for (int index = 0; index < 5; index += 1) {
        if (strcmp(mode, modes[index]) == 0) {
            return 1;
        }
    }
    return 0;
}

void field_bounds(const char *field, int *low, int *high) {
    if (strcmp(field, "tier") == 0) {
        *low = 1;
        *high = 10;
        return;
    }
    if (strcmp(field, "hp") == 0) {
        *low = 1;
        *high = 99999;
        return;
    }
    if (strcmp(field, "atk") == 0 || strcmp(field, "def") == 0 ||
        strcmp(field, "reward") == 0) {
        *low = 0;
        *high = 9999;
        return;
    }
    *low = 0;
    *high = 0;
}

int field_word_limit(const char *field) {
    if (strcmp(field, "name") == 0) {
        return MON_NAME_MAX;
    }
    if (strcmp(field, "family") == 0) {
        return FAMILY_MAX;
    }
    if (strcmp(field, "weakness") == 0) {
        return WEAK_MAX;
    }
    return 0;
}

void to_upper(char *text) {
    for (size_t index = 0; text[index] != '\0'; index += 1) {
        char ch = text[index];
        if (ch >= 'a' && ch <= 'z') {
            text[index] = (char)(ch - 'a' + 'A');
        }
    }
}

void copy_token(char *dst, size_t cap, const char *src) {
    if (cap == 0) {
        return;
    }
    size_t len = strlen(src);
    if (len >= cap) {
        len = cap - 1;
    }
    memcpy(dst, src, len);
    dst[len] = '\0';
}

const char *code_name(ResultCode code) {
    switch (code) {
    case RC_ARG:
        return "ARG";
    case RC_DOMAIN:
        return "DOMAIN";
    case RC_DUP:
        return "DUP";
    case RC_NOENT:
        return "NOENT";
    case RC_FULL:
        return "FULL";
    case RC_FIELD:
        return "FIELD";
    case RC_ALREADY:
        return "ALREADY";
    case RC_UNDO:
        return "UNDO";
    case RC_CMD:
        return "CMD";
    default:
        return "OK";
    }
}

void buf_reset(char *buf) {
    buf[0] = '\0';
}

void buf_append(char *buf, const char *fmt, ...) {
    size_t used = strlen(buf);
    if (used >= OUT_MAX) {
        return;
    }
    va_list args;
    va_start(args, fmt);
    vsnprintf(buf + used, (size_t)OUT_MAX - used, fmt, args);
    va_end(args);
}
