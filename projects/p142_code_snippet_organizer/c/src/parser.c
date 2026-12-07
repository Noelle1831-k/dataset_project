#include "app.h"

#include <ctype.h>

static int chars_ok(const char *value, int limit) {
    int length = (int)strlen(value);
    if (length < 1 || length > limit) {
        return 0;
    }
    int i = 0;
    while (value[i] != '\0') {
        char ch = value[i];
        if (!(isalnum((unsigned char)ch) || ch == '_' || ch == '-')) {
            return 0;
        }
        i += 1;
    }
    return 1;
}

int tokenize_line(const char *line, char tokens[][TOKEN_MAX], int limit) {
    int count = 0;
    int pos = 0;
    int len = 0;
    while (line[pos] != '\0') {
        while (line[pos] != '\0' && isspace((unsigned char)line[pos])) {
            pos += 1;
        }
        if (line[pos] == '\0') {
            break;
        }
        if (count >= limit) {
            return count;
        }
        len = 0;
        while (line[pos] != '\0' && !isspace((unsigned char)line[pos])) {
            if (len < TOKEN_MAX - 1) {
                tokens[count][len] = line[pos];
                len += 1;
            }
            pos += 1;
        }
        tokens[count][len] = '\0';
        count += 1;
    }
    return count;
}

int parse_uint_token(const char *token, int upper, int *out) {
    if (token[0] == '\0') {
        return 0;
    }
    long long value = 0;
    int pos = 0;
    while (token[pos] != '\0') {
        char ch = token[pos];
        if (ch < '0' || ch > '9') {
            return 0;
        }
        value = value * 10 + (ch - '0');
        if (value > upper) {
            return 0;
        }
        pos += 1;
    }
    *out = (int)value;
    return 1;
}

int valid_id(const char *value) {
    return chars_ok(value, 12);
}

int valid_lang(const char *value) {
    return chars_ok(value, 10);
}

int valid_tag(const char *value) {
    return chars_ok(value, 12);
}

int parse_tags_token(const char *token, char tags[][TAG_MAX], int *count) {
    char parts[MAX_TAGS][TAG_MAX];
    int part_count = 0;
    int len = 0;
    *count = 0;
    if (strcmp(token, "-") == 0) {
        return 1;
    }
    int pos = 0;
    while (1) {
        char ch = token[pos];
        if (ch == ',' || ch == '\0') {
            if (part_count >= MAX_TAGS || len < 1 || len >= TAG_MAX) {
                return 0;
            }
            parts[part_count][len] = '\0';
            part_count += 1;
            len = 0;
            if (ch == '\0') {
                break;
            }
        } else {
            if (len >= TAG_MAX - 1) {
                return 0;
            }
            parts[part_count][len] = ch;
            len += 1;
        }
        pos += 1;
    }
    for (int i = 0; i < part_count; ++i) {
        if (!valid_tag(parts[i])) {
            return 0;
        }
    }
    for (int i = 0; i < part_count; ++i) {
        for (int j = i + 1; j < part_count; ++j) {
            if (strcmp(parts[j], parts[i]) < 0) {
                char swap[TAG_MAX];
                strcpy(swap, parts[i]);
                strcpy(parts[i], parts[j]);
                strcpy(parts[j], swap);
            }
        }
    }
    for (int i = 1; i < part_count; ++i) {
        if (strcmp(parts[i - 1], parts[i]) == 0) {
            return 0;
        }
    }
    for (int i = 0; i < part_count; ++i) {
        strcpy(tags[i], parts[i]);
    }
    *count = part_count;
    return 1;
}

int parse_size_token(const char *token, int *out) {
    if (!parse_uint_token(token, 100000, out)) {
        return 0;
    }
    return *out >= 1;
}

int parse_score_token(const char *token, int *out) {
    return parse_uint_token(token, 100, out);
}

int parse_bound_token(const char *token, int *out) {
    return parse_uint_token(token, 100000, out);
}

int parse_k_token(const char *token, int *out) {
    if (!parse_uint_token(token, 100, out)) {
        return 0;
    }
    return *out >= 1;
}

void tag_csv(const char tags[][TAG_MAX], int count, char *out) {
    out[0] = '\0';
    if (count == 0) {
        strcpy(out, "-");
        return;
    }
    for (int i = 0; i < count; ++i) {
        if (i > 0) {
            strcat(out, ",");
        }
        strcat(out, tags[i]);
    }
}
