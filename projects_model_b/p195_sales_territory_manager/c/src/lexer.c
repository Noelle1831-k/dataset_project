#include "common.h"

static bool word_char(char ch, bool allow_underscore) {
    if ((ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z')) {
        return true;
    }
    if (ch >= '0' && ch <= '9') {
        return true;
    }
    return ch == '-' || (allow_underscore && ch == '_');
}

int lex_split(char *line, char **tokens, int max_tokens) {
    int count = 0;
    char *cursor = line;
    while (*cursor != '\0') {
        while (*cursor != '\0' && isspace((unsigned char)*cursor)) {
            *cursor = '\0';
            cursor++;
        }
        if (*cursor == '\0') {
            break;
        }
        if (count >= max_tokens) {
            return count;
        }
        tokens[count++] = cursor;
        while (*cursor != '\0' && !isspace((unsigned char)*cursor)) {
            cursor++;
        }
    }
    return count;
}

bool lex_parse_uint(const char *token, int64_t *value) {
    size_t length = strlen(token);
    if (length == 0 || length > 12) {
        return false;
    }
    int64_t parsed = 0;
    for (size_t index = 0; index < length; index++) {
        char ch = token[index];
        if (ch < '0' || ch > '9') {
            return false;
        }
        parsed = parsed * 10 + (ch - '0');
        if (parsed > MAX_INT) {
            return false;
        }
    }
    *value = parsed;
    return true;
}

bool lex_valid_ident(const char *token) {
    size_t length = strlen(token);
    if (length < 1 || length > 16) {
        return false;
    }
    for (size_t index = 0; index < length; index++) {
        if (!word_char(token[index], true)) {
            return false;
        }
    }
    return true;
}

bool lex_valid_name(const char *token) {
    size_t length = strlen(token);
    if (length < 1 || length > 24) {
        return false;
    }
    for (size_t index = 0; index < length; index++) {
        if (!word_char(token[index], true)) {
            return false;
        }
    }
    return true;
}

bool lex_normalize_region(const char *token, char *region, size_t cap) {
    size_t length = strlen(token);
    if (length < 2 || length > 8 || cap < 9) {
        return false;
    }
    for (size_t index = 0; index < length; index++) {
        char ch = token[index];
        if (!word_char(ch, false)) {
            return false;
        }
        region[index] = (char)toupper((unsigned char)ch);
    }
    region[length] = '\0';
    return true;
}

bool lex_parse_kv(char *token, char **key, char **value) {
    char *cut = strchr(token, '=');
    if (cut == NULL || cut == token || cut[1] == '\0') {
        return false;
    }
    if (strchr(cut + 1, '=') != NULL) {
        return false;
    }
    *cut = '\0';
    *key = token;
    *value = cut + 1;
    for (char *cursor = *key; *cursor != '\0'; cursor++) {
        *cursor = (char)tolower((unsigned char)*cursor);
    }
    return true;
}

bool lex_parse_enum(const char *token, const char *const *allowed, int count,
                    char *out, size_t cap) {
    size_t length = strlen(token);
    if (length >= cap) {
        return false;
    }
    for (size_t index = 0; index < length; index++) {
        out[index] = (char)tolower((unsigned char)token[index]);
    }
    out[length] = '\0';
    for (int index = 0; index < count; index++) {
        if (strcmp(out, allowed[index]) == 0) {
            return true;
        }
    }
    return false;
}

void lex_upper(const char *source, char *target, size_t cap) {
    size_t index = 0;
    while (source[index] != '\0' && index + 1 < cap) {
        target[index] = (char)toupper((unsigned char)source[index]);
        index++;
    }
    target[index] = '\0';
}
