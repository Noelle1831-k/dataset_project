#include "app.h"

int tokenize(const char *line, char tokens[][TOKEN_MAX], int max_tokens) {
    const char *p = line;
    int count = 0;
    while (*p != '\0' && isspace((unsigned char)*p)) {
        p++;
    }
    if (*p == '\0' || *p == '#') {
        return 0;
    }
    while (*p != '\0' && count < max_tokens) {
        while (*p != '\0' && isspace((unsigned char)*p)) {
            p++;
        }
        if (*p == '\0') {
            break;
        }
        int len = 0;
        while (*p != '\0' && !isspace((unsigned char)*p)) {
            if (len < TOKEN_MAX - 1) {
                tokens[count][len] = *p;
                len++;
            }
            p++;
        }
        tokens[count][len] = '\0';
        if (strcmp(tokens[count], "|") == 0) {
            continue;
        }
        count++;
    }
    return count;
}

bool parse_int(const char *token, long long *out) {
    if (token == NULL || token[0] == '\0') {
        return false;
    }
    int sign = 1;
    size_t pos = 0;
    if (token[0] == '+') {
        pos = 1;
    } else if (token[0] == '-') {
        sign = -1;
        pos = 1;
    }
    if (token[pos] == '\0') {
        return false;
    }
    long long value = 0;
    while (token[pos] != '\0') {
        char ch = token[pos];
        if (ch < '0' || ch > '9') {
            return false;
        }
        value = value * 10 + (ch - '0');
        if (value > 1000000000000000LL) {
            return false;
        }
        pos++;
    }
    *out = sign * value;
    return true;
}

bool is_word(const char *token, int max_len) {
    if (token == NULL) {
        return false;
    }
    int len = (int)strlen(token);
    if (len < 1 || len > max_len) {
        return false;
    }
    for (int i = 0; i < len; i++) {
        char ch = token[i];
        if (isalnum((unsigned char)ch) || ch == '_' || ch == '-') {
            continue;
        }
        return false;
    }
    return true;
}

bool is_valid_id(const char *token) {
    return is_word(token, ID_MAX_LEN);
}

bool normalize_domain(const char *token, char *out) {
    if (token == NULL) {
        return false;
    }
    char upper[8];
    int len = (int)strlen(token);
    if (len < 1 || len >= (int)sizeof(upper)) {
        return false;
    }
    for (int i = 0; i < len; i++) {
        upper[i] = (char)toupper((unsigned char)token[i]);
    }
    upper[len] = '\0';
    if (strcmp(upper, "ATOM") != 0 && strcmp(upper, "ECO") != 0 &&
        strcmp(upper, "CHEM") != 0 && strcmp(upper, "ASTRO") != 0) {
        return false;
    }
    strcpy(out, upper);
    return true;
}

bool split_tags(const char *token, char tags[][ID_MAX_LEN + 1], int *count) {
    *count = 0;
    if (token == NULL) {
        return false;
    }
    if (strcmp(token, "-") == 0) {
        return true;
    }
    char work[512];
    if (strlen(token) >= sizeof(work)) {
        return false;
    }
    strcpy(work, token);
    char *cursor = work;
    while (true) {
        char *comma = strchr(cursor, ',');
        if (comma != NULL) {
            *comma = '\0';
        }
        if (!is_word(cursor, ID_MAX_LEN)) {
            return false;
        }
        bool duplicate = false;
        for (int i = 0; i < *count; i++) {
            if (strcmp(tags[i], cursor) == 0) {
                duplicate = true;
                break;
            }
        }
        if (!duplicate) {
            if (*count >= TAG_MAX_COUNT) {
                return false;
            }
            strcpy(tags[*count], cursor);
            (*count)++;
        }
        if (comma == NULL) {
            break;
        }
        cursor = comma + 1;
    }
    return true;
}

bool int_in_range(const char *token, long long low, long long high,
                  long long *value, const char **err) {
    long long parsed = 0;
    if (!parse_int(token, &parsed)) {
        *err = "BAD_NUM";
        return false;
    }
    if (parsed < low || parsed > high) {
        *err = "BAD_RANGE";
        return false;
    }
    *value = parsed;
    return true;
}
