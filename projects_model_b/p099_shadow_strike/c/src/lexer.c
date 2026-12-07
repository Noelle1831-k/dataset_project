#include "common.h"

static bool key_valid(const char *key)
{
    bool has_letter = false;
    size_t index;
    size_t length = strlen(key);
    if (length == 0 || length >= MAX_KEY) {
        return false;
    }
    for (index = 0; index < length; ++index) {
        char ch = key[index];
        if (ch >= 'a' && ch <= 'z') {
            has_letter = true;
        } else if (ch != '_') {
            return false;
        }
    }
    return has_letter;
}

const char *lex_tokenize(const char *line, Parsed *parsed)
{
    const char *cursor = line;
    int tokens = 0;
    parsed->argc = 0;
    if (strlen(line) >= MAX_LINE) {
        return "SYNTAX";
    }
    while (*cursor != '\0') {
        char token[MAX_TOKEN];
        size_t length = 0;
        while (*cursor != '\0' && isspace((unsigned char)*cursor)) {
            cursor++;
        }
        if (*cursor == '\0') {
            break;
        }
        while (*cursor != '\0' && !isspace((unsigned char)*cursor)) {
            if (length + 1 >= MAX_TOKEN) {
                return "SYNTAX";
            }
            token[length++] = *cursor++;
        }
        token[length] = '\0';
        tokens++;
        if (tokens > MAX_TOKENS) {
            return "SYNTAX";
        }
        if (tokens == 1) {
            size_t index;
            if (length >= sizeof(parsed->command)) {
                return "SYNTAX";
            }
            for (index = 0; index < length; ++index) {
                if (token[index] < 'A' || token[index] > 'Z') {
                    return "SYNTAX";
                }
            }
            strcpy(parsed->command, token);
            continue;
        }
        char *separator = strchr(token, '=');
        if (separator == NULL || separator == token) {
            return "SYNTAX";
        }
        *separator = '\0';
        if (!key_valid(token) || lex_has(parsed, token)) {
            return "SYNTAX";
        }
        if (strlen(separator + 1) >= MAX_VALUE) {
            return "SYNTAX";
        }
        strcpy(parsed->args[parsed->argc].key, token);
        strcpy(parsed->args[parsed->argc].value, separator + 1);
        parsed->argc++;
    }
    if (tokens == 0) {
        return "SYNTAX";
    }
    return NULL;
}

bool lex_has(const Parsed *parsed, const char *key)
{
    int index;
    for (index = 0; index < parsed->argc; ++index) {
        if (strcmp(parsed->args[index].key, key) == 0) {
            return true;
        }
    }
    return false;
}

const char *lex_ensure_keys(const Parsed *parsed, const char *allowed[], int count)
{
    int index;
    for (index = 0; index < parsed->argc; ++index) {
        int allowed_index;
        bool found = false;
        for (allowed_index = 0; allowed_index < count; ++allowed_index) {
            if (strcmp(parsed->args[index].key, allowed[allowed_index]) == 0) {
                found = true;
                break;
            }
        }
        if (!found) {
            return "SYNTAX";
        }
    }
    return NULL;
}

static const char *parse_int(const char *text, int64_t *out)
{
    size_t index = 0;
    bool negative = false;
    int64_t value = 0;
    if (text[0] == '+' || text[0] == '-') {
        negative = text[0] == '-';
        index = 1;
    }
    if (text[index] == '\0') {
        return "SYNTAX";
    }
    for (; text[index] != '\0'; ++index) {
        char ch = text[index];
        int digit;
        if (ch < '0' || ch > '9') {
            return "SYNTAX";
        }
        digit = ch - '0';
        if (value > (INT64_MAX - digit) / 10) {
            return "RANGE";
        }
        value = value * 10 + digit;
    }
    *out = negative ? -value : value;
    return NULL;
}

const char *lex_require_int(const Parsed *parsed, const char *key,
                            int64_t low, int64_t high, int64_t *out)
{
    int index;
    for (index = 0; index < parsed->argc; ++index) {
        if (strcmp(parsed->args[index].key, key) == 0) {
            const char *error = parse_int(parsed->args[index].value, out);
            if (error != NULL) {
                return error;
            }
            if (*out < low || *out > high) {
                return "RANGE";
            }
            return NULL;
        }
    }
    return "SYNTAX";
}

const char *lex_optional_int(const Parsed *parsed, const char *key,
                             int64_t low, int64_t high, int64_t fallback,
                             int64_t *out)
{
    if (!lex_has(parsed, key)) {
        *out = fallback;
        return NULL;
    }
    return lex_require_int(parsed, key, low, high, out);
}

const char *lex_require_id(const Parsed *parsed, const char *key, char out[MAX_ID + 1])
{
    int index;
    for (index = 0; index < parsed->argc; ++index) {
        if (strcmp(parsed->args[index].key, key) == 0) {
            const char *value = parsed->args[index].value;
            size_t length = strlen(value);
            size_t offset;
            if (length == 0 || length > MAX_ID) {
                return "SYNTAX";
            }
            for (offset = 0; offset < length; ++offset) {
                char ch = value[offset];
                bool valid = (ch >= 'a' && ch <= 'z') ||
                             (ch >= 'A' && ch <= 'Z') ||
                             (ch >= '0' && ch <= '9') || ch == '_' || ch == '-';
                if (!valid) {
                    return "SYNTAX";
                }
            }
            strcpy(out, value);
            return NULL;
        }
    }
    return "SYNTAX";
}
