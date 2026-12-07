#include "common.h"

static const char *const k_langs[] = {"py", "js", "cpp", "c", NULL};
static const char k_code_chars[] =
    "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789{}();=+-*/%<>!&|.,:_'\"[]#?";

static void copy_text(char *target, size_t capacity, const char *source) {
    if (capacity == 0) {
        return;
    }
    size_t index = 0;
    while (source[index] != '\0' && index + 1 < capacity) {
        target[index] = source[index];
        index += 1;
    }
    target[index] = '\0';
}

StatusCode lex_parse_line(const char *line, char command[MAX_CMD], Params *params) {
    const char *cursor = line;
    char token[MAX_TOKEN];
    size_t length = 0;
    params->count = 0;
    while (*cursor != '\0' && isspace((unsigned char)*cursor)) {
        cursor += 1;
    }
    length = 0;
    while (*cursor != '\0' && !isspace((unsigned char)*cursor)) {
        if (length + 1 < sizeof(token)) {
            token[length++] = *cursor;
        }
        cursor += 1;
    }
    token[length] = '\0';
    if (length == 0 || length >= MAX_CMD) {
        return ST_SYNTAX;
    }
    for (size_t index = 0; token[index] != '\0'; index += 1) {
        command[index] = (char)toupper((unsigned char)token[index]);
    }
    command[length] = '\0';
    while (true) {
        while (*cursor != '\0' && isspace((unsigned char)*cursor)) {
            cursor += 1;
        }
        if (*cursor == '\0') {
            break;
        }
        length = 0;
        while (*cursor != '\0' && !isspace((unsigned char)*cursor)) {
            if (length + 1 < sizeof(token)) {
                token[length++] = *cursor;
            }
            cursor += 1;
        }
        token[length] = '\0';
        if (params->count >= MAX_PARAMS) {
            return ST_SYNTAX;
        }
        char *separator = strchr(token, '=');
        if (separator == NULL || separator == token || separator[1] == '\0') {
            return ST_SYNTAX;
        }
        *separator = '\0';
        char *key = token;
        char *value = separator + 1;
        for (size_t index = 0; key[index] != '\0'; index += 1) {
            key[index] = (char)tolower((unsigned char)key[index]);
        }
        for (int index = 0; index < params->count; index += 1) {
            if (strcmp(params->items[index].key, key) == 0) {
                return ST_SYNTAX;
            }
        }
        copy_text(params->items[params->count].key,
                  sizeof(params->items[params->count].key), key);
        copy_text(params->items[params->count].value,
                  sizeof(params->items[params->count].value), value);
        params->count += 1;
    }
    return ST_OK;
}

bool lex_has(const Params *params, const char *key) {
    for (int index = 0; index < params->count; index += 1) {
        if (strcmp(params->items[index].key, key) == 0) {
            return true;
        }
    }
    return false;
}

static const char *lex_value(const Params *params, const char *key) {
    for (int index = 0; index < params->count; index += 1) {
        if (strcmp(params->items[index].key, key) == 0) {
            return params->items[index].value;
        }
    }
    return NULL;
}

StatusCode lex_require(const Params *params, const char *const allowed[],
                       const char *const required[]) {
    for (int index = 0; index < params->count; index += 1) {
        bool found = false;
        for (int name = 0; allowed[name] != NULL; name += 1) {
            if (strcmp(params->items[index].key, allowed[name]) == 0) {
                found = true;
            }
        }
        if (!found) {
            return ST_SYNTAX;
        }
    }
    for (int name = 0; required[name] != NULL; name += 1) {
        if (!lex_has(params, required[name])) {
            return ST_SYNTAX;
        }
    }
    return ST_OK;
}

StatusCode lex_get_int(const Params *params, const char *key, int minimum,
                       int maximum, int *value) {
    const char *text = lex_value(params, key);
    if (text == NULL || *text == '\0') {
        return ST_BAD_ARG;
    }
    int64_t number = 0;
    size_t digits = 0;
    for (const char *cursor = text; *cursor != '\0'; cursor += 1) {
        if (!isdigit((unsigned char)*cursor)) {
            return ST_BAD_ARG;
        }
        digits += 1;
    }
    if (digits > 12) {
        return ST_RANGE;
    }
    number = strtoll(text, NULL, 10);
    if (number < minimum || number > maximum) {
        return ST_RANGE;
    }
    *value = (int)number;
    return ST_OK;
}

StatusCode lex_get_id(const Params *params, const char *key, char out[MAX_ID + 1]) {
    const char *text = lex_value(params, key);
    if (text == NULL || *text == '\0' || strlen(text) > MAX_ID) {
        return ST_BAD_ARG;
    }
    for (const char *cursor = text; *cursor != '\0'; cursor += 1) {
        if (!isalnum((unsigned char)*cursor) && *cursor != '_' && *cursor != '-') {
            return ST_BAD_ARG;
        }
    }
    copy_text(out, MAX_ID + 1, text);
    return ST_OK;
}

StatusCode lex_get_lang(const Params *params, const char *key, char out[5]) {
    const char *text = lex_value(params, key);
    if (text == NULL) {
        return ST_BAD_ARG;
    }
    char lower[5];
    size_t length = strlen(text);
    if (length >= sizeof(lower)) {
        return ST_BAD_ARG;
    }
    for (size_t index = 0; index <= length; index += 1) {
        lower[index] = (char)tolower((unsigned char)text[index]);
    }
    for (int index = 0; k_langs[index] != NULL; index += 1) {
        if (strcmp(lower, k_langs[index]) == 0) {
            copy_text(out, 5, lower);
            return ST_OK;
        }
    }
    return ST_BAD_ARG;
}

StatusCode lex_get_code(const Params *params, const char *key, char out[MAX_CODE + 1]) {
    const char *text = lex_value(params, key);
    if (text == NULL || *text == '\0' || strlen(text) > MAX_CODE) {
        return ST_BAD_ARG;
    }
    for (const char *cursor = text; *cursor != '\0'; cursor += 1) {
        if (strchr(k_code_chars, *cursor) == NULL) {
            return ST_BAD_ARG;
        }
    }
    copy_text(out, MAX_CODE + 1, text);
    return ST_OK;
}

StatusCode lex_steps(const Params *params, const char *key, int *steps) {
    return lex_get_int(params, key, 1, 8, steps);
}
