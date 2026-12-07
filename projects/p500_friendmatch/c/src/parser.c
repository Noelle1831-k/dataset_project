#include "app.h"
#include <ctype.h>

static int alpha_char(char ch) {
    return (ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z');
}

static int alnum_char(char ch) {
    return alpha_char(ch) || (ch >= '0' && ch <= '9');
}

static int tag_char(char ch) {
    return (ch >= 'a' && ch <= 'z') || (ch >= '0' && ch <= '9') ||
           ch == '_' || ch == '-';
}

int tokenize_line(char *line, char **tokens, int max_tokens) {
    int count = 0;
    char *cursor = line;
    while (*cursor != '\0') {
        while (*cursor != '\0' && isspace((unsigned char)*cursor)) {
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
        while (*cursor != '\0' && !isspace((unsigned char)*cursor)) {
            cursor += 1;
        }
        if (*cursor != '\0') {
            *cursor = '\0';
            cursor += 1;
        }
    }
    return count;
}

int parse_int(const char *token, int *out) {
    if (token == NULL || *token == '\0') {
        return 0;
    }
    int index = 0;
    int negative = 0;
    if (token[0] == '+' || token[0] == '-') {
        negative = token[0] == '-';
        index = 1;
    }
    if (token[index] == '\0') {
        return 0;
    }
    long long value = 0;
    while (token[index] != '\0') {
        char ch = token[index];
        if (ch < '0' || ch > '9') {
            return 0;
        }
        value = value * 10 + (ch - '0');
        if (value > 1000000LL) {
            return 0;
        }
        index += 1;
    }
    *out = negative ? (int)(-value) : (int)value;
    return 1;
}

int valid_id(const char *token) {
    if (token == NULL || *token == '\0') {
        return 0;
    }
    size_t length = strlen(token);
    if (length > ID_LEN || !alnum_char(token[0])) {
        return 0;
    }
    for (size_t i = 1; i < length; i += 1) {
        if (!alnum_char(token[i]) && token[i] != '_' && token[i] != '-') {
            return 0;
        }
    }
    return 1;
}

int valid_word(const char *token) {
    if (token == NULL || *token == '\0') {
        return 0;
    }
    size_t length = strlen(token);
    if (length > WORD_LEN || !alpha_char(token[0])) {
        return 0;
    }
    for (size_t i = 1; i < length; i += 1) {
        if (!alnum_char(token[i]) && token[i] != '_' && token[i] != '-') {
            return 0;
        }
    }
    return 1;
}

int parse_interests(const char *text, char out[][TAG_LEN + 1], int *count) {
    *count = 0;
    if (text == NULL || *text == '\0') {
        return 0;
    }
    const char *cursor = text;
    while (1) {
        const char *comma = strchr(cursor, ',');
        size_t length = comma == NULL ? strlen(cursor) : (size_t)(comma - cursor);
        if (length == 0 || length > TAG_LEN || *count >= MAX_INTERESTS) {
            return 0;
        }
        char tag[TAG_LEN + 1];
        for (size_t i = 0; i < length; i += 1) {
            tag[i] = (char)tolower((unsigned char)cursor[i]);
        }
        tag[length] = '\0';
        if (!alnum_char(tag[0])) {
            return 0;
        }
        for (size_t i = 1; i < length; i += 1) {
            if (!tag_char(tag[i])) {
                return 0;
            }
        }
        for (int i = 0; i < *count; i += 1) {
            if (strcmp(out[i], tag) == 0) {
                return 0;
            }
        }
        strcpy(out[*count], tag);
        *count += 1;
        if (comma == NULL) {
            break;
        }
        cursor = comma + 1;
    }
    return *count > 0;
}

int contains_interest(const Profile *profile, const char *tag) {
    for (int i = 0; i < profile->interest_count; i += 1) {
        if (strcmp(profile->interests[i], tag) == 0) {
            return 1;
        }
    }
    return 0;
}

int normalize_city(const char *token, char *out) {
    if (!valid_word(token)) {
        return 0;
    }
    size_t length = strlen(token);
    for (size_t i = 0; i < length; i += 1) {
        out[i] = (char)tolower((unsigned char)token[i]);
    }
    out[length] = '\0';
    return 1;
}
