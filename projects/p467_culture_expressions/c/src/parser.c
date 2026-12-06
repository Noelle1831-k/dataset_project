#include "app.h"

int tokenize(char *line, char **tokens, int max_tokens) {
    int count = 0;
    char *part = strtok(line, " \t\r\n");
    while (part != NULL) {
        if (count >= max_tokens) {
            return -1;
        }
        tokens[count] = part;
        count += 1;
        part = strtok(NULL, " \t\r\n");
    }
    return count;
}

bool parse_uint(const char *text, int *value) {
    if (text == NULL || text[0] == '\0') {
        return false;
    }
    int result = 0;
    for (size_t pos = 0; text[pos] != '\0'; pos += 1) {
        char ch = text[pos];
        if (ch < '0' || ch > '9') {
            return false;
        }
        if (result > 100000) {
            return false;
        }
        result = result * 10 + (ch - '0');
    }
    if (result > 1000000) {
        return false;
    }
    *value = result;
    return true;
}

bool valid_token(const char *text, size_t limit) {
    size_t length = strlen(text);
    if (length == 0 || length > limit) {
        return false;
    }
    for (size_t pos = 0; pos < length; pos += 1) {
        char ch = text[pos];
        bool alnum = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z') || (ch >= '0' && ch <= '9');
        if (pos == 0 && !alnum) {
            return false;
        }
        if (!alnum && ch != '_' && ch != '-') {
            return false;
        }
    }
    return true;
}

bool valid_id(const char *text) {
    return valid_token(text, MAX_ID);
}

bool valid_name(const char *text) {
    return valid_token(text, MAX_NAME);
}

bool valid_title(const char *text) {
    return valid_token(text, MAX_TITLE);
}

bool valid_form(const char *text) {
    return strcmp(text, "music") == 0 || strcmp(text, "dance") == 0 ||
           strcmp(text, "art") == 0 || strcmp(text, "story") == 0;
}

int field_index(const char *text) {
    if (strcmp(text, "culture") == 0) {
        return 0;
    }
    if (strcmp(text, "form") == 0) {
        return 1;
    }
    if (strcmp(text, "title") == 0) {
        return 2;
    }
    if (strcmp(text, "duration") == 0) {
        return 3;
    }
    if (strcmp(text, "rating") == 0) {
        return 4;
    }
    return -1;
}

bool split_filter(const char *token, char *key, size_t key_size, char *value, size_t value_size) {
    const char *at = strchr(token, '=');
    if (at == NULL || at == token) {
        return false;
    }
    size_t key_length = (size_t)(at - token);
    size_t value_length = strlen(at + 1);
    if (key_length == 0 || key_length >= key_size || value_length == 0 || value_length >= value_size) {
        return false;
    }
    memcpy(key, token, key_length);
    key[key_length] = '\0';
    memcpy(value, at + 1, value_length);
    value[value_length] = '\0';
    return true;
}
