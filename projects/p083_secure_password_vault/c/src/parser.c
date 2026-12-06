#include "app.h"

static int is_space(char ch) {
    return ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n' || ch == '\v' || ch == '\f';
}

static int alnum_char(char ch) {
    if (ch >= 'a' && ch <= 'z') {
        return 1;
    }
    if (ch >= 'A' && ch <= 'Z') {
        return 1;
    }
    return ch >= '0' && ch <= '9';
}

int tokenize(char *line, char **tokens, int max_tokens) {
    int count = 0;
    char *cursor = line;
    while (*cursor != '\0') {
        while (*cursor != '\0' && is_space(*cursor)) {
            cursor += 1;
        }
        if (*cursor == '\0') {
            break;
        }
        if (count >= max_tokens) {
            return -1;
        }
        tokens[count] = cursor;
        count += 1;
        while (*cursor != '\0' && !is_space(*cursor)) {
            cursor += 1;
        }
        if (*cursor != '\0') {
            *cursor = '\0';
            cursor += 1;
        }
    }
    return count;
}

int parse_uint(const char *token, int low, int high, int *out) {
    int value = 0;
    size_t index;
    if (token == NULL || strlen(token) == 0 || strlen(token) > MAX_ID_DIGITS) {
        return 0;
    }
    for (index = 0; token[index] != '\0'; index += 1) {
        char ch = token[index];
        if (ch < '0' || ch > '9') {
            return 0;
        }
        value = value * 10 + (ch - '0');
        if (value > high) {
            return 0;
        }
    }
    if (value < low) {
        return 0;
    }
    *out = value;
    return 1;
}

int valid_vault_name(const char *token) {
    size_t index;
    size_t size;
    if (token == NULL) {
        return 0;
    }
    size = strlen(token);
    if (size == 0 || size > VAULT_NAME_MAX) {
        return 0;
    }
    for (index = 0; index < size; index += 1) {
        char ch = token[index];
        if (!alnum_char(ch) && ch != '_') {
            return 0;
        }
    }
    return 1;
}

int valid_site(const char *token) {
    size_t index;
    size_t size;
    if (token == NULL) {
        return 0;
    }
    size = strlen(token);
    if (size == 0 || size > SITE_MAX) {
        return 0;
    }
    for (index = 0; index < size; index += 1) {
        char ch = token[index];
        if (alnum_char(ch)) {
            continue;
        }
        if (ch != '.' && ch != '-' && ch != '_') {
            return 0;
        }
    }
    return 1;
}

int valid_search(const char *token) {
    size_t index;
    size_t size;
    if (token == NULL) {
        return 0;
    }
    size = strlen(token);
    if (size == 0 || size > SEARCH_MAX) {
        return 0;
    }
    for (index = 0; index < size; index += 1) {
        unsigned char code = (unsigned char)token[index];
        if (code < 33 || code > 126) {
            return 0;
        }
    }
    return 1;
}

int valid_password(const char *token) {
    size_t index;
    size_t size;
    if (token == NULL) {
        return 0;
    }
    size = strlen(token);
    if (size < PASSWORD_MIN || size > PASSWORD_MAX) {
        return 0;
    }
    for (index = 0; index < size; index += 1) {
        unsigned char code = (unsigned char)token[index];
        if (code < 33 || code > 126) {
            return 0;
        }
    }
    return 1;
}

int char_class(char ch) {
    if (ch >= 'a' && ch <= 'z') {
        return 0;
    }
    if (ch >= 'A' && ch <= 'Z') {
        return 1;
    }
    if (ch >= '0' && ch <= '9') {
        return 2;
    }
    return 3;
}

int mode_classes(const char *mode, int *ids, int *count) {
    size_t index;
    size_t size;
    int found;
    if (mode == NULL) {
        return 0;
    }
    size = strlen(mode);
    if (size == 0 || size > 4) {
        return 0;
    }
    *count = 0;
    for (index = 0; index < size; index += 1) {
        char ch = mode[index];
        int cid = -1;
        int scan;
        if (ch == 'L') {
            cid = 0;
        } else if (ch == 'U') {
            cid = 1;
        } else if (ch == 'D') {
            cid = 2;
        } else if (ch == 'S') {
            cid = 3;
        } else {
            return 0;
        }
        found = 0;
        for (scan = 0; scan < *count; scan += 1) {
            if (ids[scan] == cid) {
                found = 1;
                break;
            }
        }
        if (!found) {
            ids[*count] = cid;
            *count += 1;
        }
    }
    return 1;
}

void to_upper(char *text) {
    size_t index;
    for (index = 0; text[index] != '\0'; index += 1) {
        char ch = text[index];
        if (ch >= 'a' && ch <= 'z') {
            text[index] = (char)(ch - 32);
        }
    }
}
