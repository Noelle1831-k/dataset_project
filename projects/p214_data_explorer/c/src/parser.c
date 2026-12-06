#include "app.h"

void fail(const char *code) {
    printf("ERR %s\n", code);
}

int tokenize(char *line, char *tokens[], int max_tokens) {
    int count = 0;
    char *cursor = line;
    while (*cursor != '\0') {
        while (*cursor == ' ' || *cursor == '\t' || *cursor == '\r' || *cursor == '\n') {
            cursor += 1;
        }
        if (*cursor == '\0') {
            break;
        }
        if (count >= max_tokens) {
            break;
        }
        tokens[count] = cursor;
        count += 1;
        while (*cursor != '\0' && *cursor != ' ' && *cursor != '\t' && *cursor != '\r' && *cursor != '\n') {
            cursor += 1;
        }
        if (*cursor != '\0') {
            *cursor = '\0';
            cursor += 1;
        }
    }
    return count;
}

int valid_name(const char *tok) {
    int length = 0;
    if (tok == NULL) {
        return 0;
    }
    while (tok[length] != '\0') {
        length += 1;
    }
    if (length == 0 || length >= MAX_NAME) {
        return 0;
    }
    for (int i = 0; i < length; i += 1) {
        char ch = tok[i];
        int alpha = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z');
        int digit = ch >= '0' && ch <= '9';
        if (!alpha && !digit && ch != '_') {
            return 0;
        }
    }
    return 1;
}

int parse_int(const char *tok, long long *out) {
    if (tok == NULL || *tok == '\0') {
        return 0;
    }
    int start = 0;
    int negative = 0;
    if (tok[0] == '+' || tok[0] == '-') {
        negative = tok[0] == '-';
        start = 1;
    }
    if (tok[start] == '\0') {
        return 0;
    }
    long long value = 0;
    for (int i = start; tok[i] != '\0'; i += 1) {
        char ch = tok[i];
        if (ch < '0' || ch > '9') {
            return 0;
        }
        value = value * 10 + (long long)(ch - '0');
        if (value > INT_LIMIT) {
            return 0;
        }
    }
    *out = negative ? -value : value;
    return 1;
}

const char *parse_cols(const char *tok, char cols[][MAX_NAME], int *ncols) {
    char buf[128];
    size_t length = strlen(tok);
    if (length >= sizeof(buf)) {
        return ERR_TOO_MANY;
    }
    memcpy(buf, tok, length + 1);
    int parts = 1;
    for (size_t i = 0; i < length; i += 1) {
        if (buf[i] == ',') {
            parts += 1;
        }
    }
    if (parts > MAX_COLS) {
        return ERR_TOO_MANY;
    }
    int count = 0;
    char *start = buf;
    char *cursor = buf;
    while (1) {
        if (*cursor == ',' || *cursor == '\0') {
            int span = (int)(cursor - start);
            char name[MAX_NAME];
            if (span <= 0 || span >= MAX_NAME) {
                return ERR_BAD_NAME;
            }
            memcpy(name, start, (size_t)span);
            name[span] = '\0';
            if (!valid_name(name)) {
                return ERR_BAD_NAME;
            }
            for (int j = 0; j < count; j += 1) {
                if (strcmp(cols[j], name) == 0) {
                    return ERR_DUP_COL;
                }
            }
            strcpy(cols[count], name);
            count += 1;
            if (*cursor == '\0') {
                break;
            }
            start = cursor + 1;
        }
        cursor += 1;
    }
    *ncols = count;
    return NULL;
}
