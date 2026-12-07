#include "common.h"

static void copy_field(char *target, size_t capacity, const char *source) {
    if (capacity == 0) {
        return;
    }
    snprintf(target, capacity, "%s", source);
}

void lex_parse(const char *line, ParsedLine *out) {
    out->command[0] = '\0';
    out->argc = 0;
    out->blank = false;
    out->error = NULL;
    size_t length = strlen(line);
    char *text = (char *)malloc(length + 1);
    if (text == NULL) {
        out->error = "SYNTAX";
        return;
    }
    memcpy(text, line, length + 1);
    char *start = text;
    while (*start != '\0' && isspace((unsigned char)*start)) {
        ++start;
    }
    char *end = text + strlen(text);
    while (end > start && isspace((unsigned char)end[-1])) {
        --end;
    }
    *end = '\0';
    if (*start == '\0') {
        out->blank = true;
        free(text);
        return;
    }
    char *cursor = start;
    bool first = true;
    while (*cursor != '\0') {
        char *token = cursor;
        while (*cursor != '\0' && !isspace((unsigned char)*cursor)) {
            ++cursor;
        }
        if (*cursor != '\0') {
            *cursor = '\0';
            ++cursor;
        }
        while (*cursor != '\0' && isspace((unsigned char)*cursor)) {
            ++cursor;
        }
        if (first) {
            if (strlen(token) >= sizeof out->command) {
                out->error = "SYNTAX";
                break;
            }
            copy_field(out->command, sizeof out->command, token);
            for (size_t index = 0; out->command[index] != '\0'; ++index) {
                out->command[index] = (char)toupper((unsigned char)out->command[index]);
            }
            first = false;
            continue;
        }
        char *equals = strchr(token, '=');
        if (equals == NULL || equals == token || equals[1] == '\0') {
            out->error = "SYNTAX";
            break;
        }
        *equals = '\0';
        const char *key = token;
        const char *value = equals + 1;
        if (strlen(key) >= LEX_KEY_LEN || strlen(value) >= LEX_VAL_LEN ||
            out->argc >= LEX_MAX_ARGS) {
            out->error = "SYNTAX";
            break;
        }
        for (int index = 0; index < out->argc; ++index) {
            if (strcmp(out->args[index].key, key) == 0) {
                out->error = "SYNTAX";
                break;
            }
        }
        if (out->error != NULL) {
            break;
        }
        for (size_t index = 0; key[index] != '\0'; ++index) {
            out->args[out->argc].key[index] =
                (char)tolower((unsigned char)key[index]);
        }
        out->args[out->argc].key[strlen(key)] = '\0';
        copy_field(out->args[out->argc].value, LEX_VAL_LEN, value);
        out->argc += 1;
    }
    if (out->error != NULL) {
        out->argc = 0;
    }
    free(text);
}

static const char *find_arg(const ParsedLine *parsed, const char *key) {
    for (int index = 0; index < parsed->argc; ++index) {
        if (strcmp(parsed->args[index].key, key) == 0) {
            return parsed->args[index].value;
        }
    }
    return NULL;
}

const char *lex_unknown(const ParsedLine *parsed, const char **allowed, int allowed_count) {
    for (int index = 0; index < parsed->argc; ++index) {
        bool known = false;
        for (int check = 0; check < allowed_count; ++check) {
            if (strcmp(parsed->args[index].key, allowed[check]) == 0) {
                known = true;
                break;
            }
        }
        if (!known) {
            return parsed->args[index].key;
        }
    }
    return NULL;
}

const char *lex_int(const ParsedLine *parsed, const char *key, int64_t low, int64_t high,
                    bool required, int64_t *out) {
    const char *raw = find_arg(parsed, key);
    if (raw == NULL) {
        return required ? "MISSING_ARG" : NULL;
    }
    if (*raw == '\0') {
        return "BAD_INT";
    }
    int64_t value = 0;
    for (size_t index = 0; raw[index] != '\0'; ++index) {
        if (!isdigit((unsigned char)raw[index])) {
            return "BAD_INT";
        }
        value = value * 10 + (raw[index] - '0');
        if (value > 1000000000LL) {
            return "BAD_RANGE";
        }
    }
    if (value < low || value > high) {
        return "BAD_RANGE";
    }
    *out = value;
    return NULL;
}

const char *lex_sport(const ParsedLine *parsed, char *out) {
    static const char *sports[] = {"running", "soccer", "basketball",
                                   "swimming", "cycling", "tennis"};
    const char *raw = find_arg(parsed, "sport");
    if (raw == NULL) {
        return "MISSING_ARG";
    }
    if (strlen(raw) >= 12) {
        return "BAD_SPORT";
    }
    copy_field(out, 12, raw);
    for (size_t index = 0; out[index] != '\0'; ++index) {
        out[index] = (char)tolower((unsigned char)out[index]);
    }
    for (size_t index = 0; index < sizeof sports / sizeof sports[0]; ++index) {
        if (strcmp(out, sports[index]) == 0) {
            return NULL;
        }
    }
    return "BAD_SPORT";
}

const char *lex_token(const ParsedLine *parsed, const char *key, char *out) {
    const char *raw = find_arg(parsed, key);
    if (raw == NULL) {
        return "MISSING_ARG";
    }
    if (!dom_is_token(raw)) {
        return "BAD_TOKEN";
    }
    copy_field(out, TOKEN_LEN + 1, raw);
    return NULL;
}
