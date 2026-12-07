#include "common.h"

static bool name_char(char ch) {
    if (ch >= '0' && ch <= '9') {
        return true;
    }
    if (ch >= 'A' && ch <= 'Z') {
        return true;
    }
    if (ch >= 'a' && ch <= 'z') {
        return true;
    }
    return ch == '_';
}

bool lex_is_name(const char *text) {
    size_t index;
    if (text == NULL || text[0] == '\0' || strlen(text) > MAX_NAME_LEN) {
        return false;
    }
    for (index = 0; text[index] != '\0'; ++index) {
        if (!name_char(text[index])) {
            return false;
        }
    }
    return true;
}

bool lex_parse_id(const char *text, char *out, size_t cap) {
    size_t length;
    if (text == NULL) {
        return false;
    }
    length = strlen(text);
    if (length == 0 || length > MAX_ID_LEN || cap <= length) {
        return false;
    }
    if (!lex_is_name(text)) {
        return false;
    }
    memcpy(out, text, length + 1);
    return true;
}

bool lex_parse_int(const char *text, int64_t low, int64_t high, int64_t *out) {
    size_t index = 0;
    int sign = 1;
    int64_t limit;
    int64_t value = 0;
    int64_t result;
    if (text == NULL || text[0] == '\0') {
        return false;
    }
    if (text[0] == '+' || text[0] == '-') {
        if (text[1] == '\0') {
            return false;
        }
        sign = text[0] == '-' ? -1 : 1;
        index = 1;
    }
    limit = sign < 0 ? -low : high;
    for (; text[index] != '\0'; ++index) {
        int64_t digit;
        if (text[index] < '0' || text[index] > '9') {
            return false;
        }
        digit = (int64_t)(text[index] - '0');
        if (value > (limit - digit) / 10) {
            return false;
        }
        value = value * 10 + digit;
    }
    result = sign * value;
    if (result < low || result > high) {
        return false;
    }
    *out = result;
    return true;
}

bool lex_parse(const char *line, Request *request) {
    char buffer[MAX_LINE];
    char *token;
    if (line == NULL || strlen(line) >= sizeof(buffer)) {
        return false;
    }
    strcpy(buffer, line);
    request->count = 0;
    token = strtok(buffer, " \t\r\n");
    if (token == NULL || strlen(token) >= sizeof(request->command)) {
        return false;
    }
    {
        size_t index;
        for (index = 0; token[index] != '\0'; ++index) {
            request->command[index] =
                (char)toupper((unsigned char)token[index]);
        }
        request->command[index] = '\0';
    }
    while ((token = strtok(NULL, " \t\r\n")) != NULL) {
        char *eq;
        if (request->count >= MAX_PARAMS) {
            return false;
        }
        eq = strchr(token, '=');
        if (eq == NULL || eq == token || eq[1] == '\0') {
            return false;
        }
        {
            size_t key_len = (size_t)(eq - token);
            size_t value_len = strlen(eq + 1);
            size_t index;
            if (key_len >= sizeof(request->keys[0]) ||
                value_len >= sizeof(request->values[0])) {
                return false;
            }
            for (index = 0; index < key_len; ++index) {
                request->keys[request->count][index] =
                    (char)tolower((unsigned char)token[index]);
            }
            request->keys[request->count][key_len] = '\0';
            memcpy(request->values[request->count], eq + 1, value_len + 1);
        }
        request->count += 1;
    }
    return true;
}

const char *lex_get(const Request *request, const char *key) {
    int index;
    for (index = request->count - 1; index >= 0; --index) {
        if (strcmp(request->keys[index], key) == 0) {
            return request->values[index];
        }
    }
    return NULL;
}

bool lex_require(const Request *request, const char **keys, int count) {
    int index;
    for (index = 0; index < count; ++index) {
        if (lex_get(request, keys[index]) == NULL) {
            return false;
        }
    }
    return true;
}

bool lex_only(const Request *request, const char **keys, int count) {
    int index;
    int allowed;
    for (index = 0; index < request->count; ++index) {
        bool matched = false;
        for (allowed = 0; allowed < count; ++allowed) {
            if (strcmp(request->keys[index], keys[allowed]) == 0) {
                matched = true;
                break;
            }
        }
        if (!matched) {
            return false;
        }
    }
    return true;
}
