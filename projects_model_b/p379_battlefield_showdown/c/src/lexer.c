#include "common.h"

static void copy_text(char *target, size_t capacity, const char *source) {
    if (capacity == 0) {
        return;
    }
    size_t length = strlen(source);
    if (length >= capacity) {
        length = capacity - 1;
    }
    memcpy(target, source, length);
    target[length] = '\0';
}

static bool word_is_alpha(const char *word) {
    if (word[0] == '\0') {
        return false;
    }
    for (int i = 0; word[i] != '\0'; ++i) {
        if (!isalpha((unsigned char)word[i])) {
            return false;
        }
    }
    return true;
}

const char *lex_ensure_keys(const LexResult *result, const char *const *keys,
                            int key_count) {
    for (int i = 0; i < result->arg_count; ++i) {
        bool found = false;
        for (int k = 0; k < key_count; ++k) {
            if (strcmp(result->args[i].key, keys[k]) == 0) {
                found = true;
                break;
            }
        }
        if (!found) {
            return "ERR SYNTAX";
        }
    }
    return NULL;
}

bool lex_has(const LexResult *result, const char *key) {
    for (int i = 0; i < result->arg_count; ++i) {
        if (strcmp(result->args[i].key, key) == 0) {
            return true;
        }
    }
    return false;
}

bool lex_parse(const char *line, LexResult *result) {
    memset(result, 0, sizeof(*result));
    char work[1024];
    copy_text(work, sizeof(work), line);
    char *start = work;
    while (*start == ' ' || *start == '\t' || *start == '\r' || *start == '\n') {
        ++start;
    }
    if (*start == '\0') {
        result->ok = true;
        return true;
    }
    char *token = strtok(start, " \t\r\n");
    int total = 0;
    while (token != NULL) {
        total += 1;
        if (total > MAX_ARGS) {
            copy_text(result->code, sizeof(result->code), "ERR SYNTAX");
            return false;
        }
        if (total == 1) {
            copy_text(result->verb, sizeof(result->verb), token);
        } else {
            char *equals = strchr(token, '=');
            if (equals == NULL || equals == token || equals[1] == '\0'
                || strchr(equals + 1, '=') != NULL) {
                copy_text(result->code, sizeof(result->code), "ERR SYNTAX");
                return false;
            }
            *equals = '\0';
            char key[16];
            char value[40];
            if (strlen(token) >= sizeof(key) || strlen(equals + 1) >= sizeof(value)) {
                copy_text(result->code, sizeof(result->code), "ERR SYNTAX");
                return false;
            }
            copy_text(key, sizeof(key), token);
            copy_text(value, sizeof(value), equals + 1);
            for (int i = 0; key[i] != '\0'; ++i) {
                key[i] = (char)tolower((unsigned char)key[i]);
            }
            for (int i = 0; i < result->arg_count; ++i) {
                if (strcmp(result->args[i].key, key) == 0) {
                    copy_text(result->code, sizeof(result->code), "ERR SYNTAX");
                    return false;
                }
            }
            copy_text(result->args[result->arg_count].key,
                      sizeof(result->args[result->arg_count].key), key);
            copy_text(result->args[result->arg_count].value,
                      sizeof(result->args[result->arg_count].value), value);
            result->arg_count += 1;
        }
        token = strtok(NULL, " \t\r\n");
    }
    for (int i = 0; result->verb[i] != '\0'; ++i) {
        result->verb[i] = (char)toupper((unsigned char)result->verb[i]);
    }
    if (!word_is_alpha(result->verb)) {
        copy_text(result->code, sizeof(result->code), "ERR SYNTAX");
        return false;
    }
    result->ok = true;
    return true;
}

static bool find_arg(const LexResult *result, const char *key,
                     const char **value) {
    for (int i = 0; i < result->arg_count; ++i) {
        if (strcmp(result->args[i].key, key) == 0) {
            *value = result->args[i].value;
            return true;
        }
    }
    return false;
}

bool lex_read_int(const LexResult *result, const char *key, int64_t low,
                  int64_t high, bool required, int64_t fallback,
                  int64_t *value, const char **error) {
    const char *raw = NULL;
    if (!find_arg(result, key, &raw)) {
        if (!required) {
            *value = fallback;
            return true;
        }
        *error = "ERR ARG";
        return false;
    }
    size_t index = 0;
    bool negative = false;
    if (raw[0] == '-') {
        negative = true;
        index = 1;
    }
    if (raw[index] == '\0') {
        *error = "ERR ARG";
        return false;
    }
    int64_t parsed = 0;
    for (; raw[index] != '\0'; ++index) {
        if (!isdigit((unsigned char)raw[index])) {
            *error = "ERR ARG";
            return false;
        }
        int digit = raw[index] - '0';
        if (parsed > (INT64_MAX - digit) / 10) {
            *error = "ERR ARG";
            return false;
        }
        parsed = parsed * 10 + digit;
    }
    if (negative) {
        parsed = -parsed;
    }
    if (parsed < low || parsed > high) {
        *error = "ERR ARG";
        return false;
    }
    *value = parsed;
    return true;
}

bool lex_read_enum(const LexResult *result, const char *key,
                   const char *const *choices, int choice_count,
                   bool required, const char *fallback, char *value,
                   size_t capacity, const char **error) {
    const char *raw = NULL;
    if (!find_arg(result, key, &raw)) {
        if (!required) {
            copy_text(value, capacity, fallback);
            return true;
        }
        *error = "ERR ARG";
        return false;
    }
    if (strlen(raw) >= capacity) {
        *error = "ERR ARG";
        return false;
    }
    copy_text(value, capacity, raw);
    for (int i = 0; value[i] != '\0'; ++i) {
        value[i] = (char)toupper((unsigned char)value[i]);
    }
    for (int i = 0; i < choice_count; ++i) {
        if (strcmp(value, choices[i]) == 0) {
            return true;
        }
    }
    *error = "ERR ARG";
    return false;
}

bool lex_read_callsign(const LexResult *result, const char *key,
                       char *value, size_t capacity, const char **error) {
    const char *raw = NULL;
    if (!find_arg(result, key, &raw)) {
        *error = "ERR ARG";
        return false;
    }
    size_t length = strlen(raw);
    if (length < 2 || length > 16 || !isalpha((unsigned char)raw[0])
        || capacity <= length) {
        *error = "ERR ARG";
        return false;
    }
    for (size_t i = 1; i < length; ++i) {
        if (!isalnum((unsigned char)raw[i]) && raw[i] != '_') {
            *error = "ERR ARG";
            return false;
        }
    }
    copy_text(value, capacity, raw);
    for (size_t i = 0; value[i] != '\0'; ++i) {
        value[i] = (char)toupper((unsigned char)value[i]);
    }
    return true;
}
