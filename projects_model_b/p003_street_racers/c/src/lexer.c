#include "common.h"

static bool command_ok(const char *text) {
    if (text[0] == '\0' || strlen(text) >= SR_COMMAND_LEN) {
        return false;
    }
    for (const char *p = text; *p != '\0'; ++p) {
        if (!isalpha((unsigned char)*p)) {
            return false;
        }
    }
    return true;
}

static bool key_ok(const char *text) {
    if (text[0] == '\0' || strlen(text) >= SR_KEY_LEN) {
        return false;
    }
    for (const char *p = text; *p != '\0'; ++p) {
        if (!isalnum((unsigned char)*p)) {
            return false;
        }
    }
    return true;
}

void lex_line(char *raw, LexedLine *out) {
    memset(out, 0, sizeof(*out));
    char *start = raw;
    while (*start != '\0' && isspace((unsigned char)*start)) {
        ++start;
    }
    char *end = start + strlen(start);
    while (end > start && isspace((unsigned char)end[-1])) {
        --end;
    }
    *end = '\0';
    if (*start == '\0') {
        snprintf(out->error, sizeof(out->error), "BLANK");
        return;
    }
    char *token = strtok(start, " \t\r\n");
    if (token == NULL || !command_ok(token)) {
        snprintf(out->error, sizeof(out->error), "SYNTAX");
        return;
    }
    for (char *p = token; *p != '\0'; ++p) {
        *p = (char)toupper((unsigned char)*p);
    }
    snprintf(out->command, sizeof(out->command), "%s", token);
    while ((token = strtok(NULL, " \t\r\n")) != NULL) {
        if (out->arg_count >= SR_MAX_ARGS) {
            snprintf(out->error, sizeof(out->error), "SYNTAX");
            return;
        }
        char *eq = strchr(token, '=');
        if (eq == NULL || strchr(eq + 1, '=') != NULL) {
            snprintf(out->error, sizeof(out->error), "SYNTAX");
            return;
        }
        *eq = '\0';
        char *key = token;
        char *value = eq + 1;
        if (key[0] == '\0' || value[0] == '\0' || strlen(value) >= SR_VALUE_LEN
            || !key_ok(key)) {
            snprintf(out->error, sizeof(out->error), "SYNTAX");
            return;
        }
        for (char *p = key; *p != '\0'; ++p) {
            *p = (char)tolower((unsigned char)*p);
        }
        for (int i = 0; i < out->arg_count; ++i) {
            if (strcmp(out->args[i].key, key) == 0) {
                snprintf(out->error, sizeof(out->error), "SYNTAX");
                return;
            }
        }
        snprintf(out->args[out->arg_count].key, SR_KEY_LEN, "%s", key);
        snprintf(out->args[out->arg_count].value, SR_VALUE_LEN, "%s", value);
        out->arg_count += 1;
    }
}

const char *lex_arg(const LexedLine *line, const char *key) {
    for (int i = 0; i < line->arg_count; ++i) {
        if (strcmp(line->args[i].key, key) == 0) {
            return line->args[i].value;
        }
    }
    return NULL;
}

bool lex_missing(const LexedLine *line, const char *const *required, int count) {
    for (int i = 0; i < count; ++i) {
        if (lex_arg(line, required[i]) == NULL) {
            return true;
        }
    }
    return false;
}

bool lex_extra(const LexedLine *line, const char *const *allowed, int count) {
    for (int i = 0; i < line->arg_count; ++i) {
        bool found = false;
        for (int j = 0; j < count; ++j) {
            if (strcmp(line->args[i].key, allowed[j]) == 0) {
                found = true;
                break;
            }
        }
        if (!found) {
            return true;
        }
    }
    return false;
}

bool lex_parse_int(const char *text, int low, int high, int *out) {
    if (text == NULL || text[0] == '\0') {
        return false;
    }
    const char *digits = text[0] == '-' ? text + 1 : text;
    if (digits[0] == '\0' || strlen(digits) > 6) {
        return false;
    }
    for (const char *p = digits; *p != '\0'; ++p) {
        if (!isdigit((unsigned char)*p)) {
            return false;
        }
    }
    long long value = strtoll(text, NULL, 10);
    if (value < low || value > high) {
        return false;
    }
    *out = (int)value;
    return true;
}

bool lex_parse_name(const char *text, char *out) {
    if (text == NULL || text[0] == '\0' || strlen(text) > SR_NAME_LEN) {
        return false;
    }
    for (const char *p = text; *p != '\0'; ++p) {
        if (!isalnum((unsigned char)*p) && *p != '_' && *p != '-') {
            return false;
        }
    }
    snprintf(out, SR_NAME_LEN + 1, "%s", text);
    return true;
}

int lex_choice(const char *text, const char *const *choices, int count) {
    if (text == NULL || strlen(text) >= SR_VALUE_LEN) {
        return -1;
    }
    char lower[SR_VALUE_LEN];
    snprintf(lower, sizeof(lower), "%s", text);
    for (char *p = lower; *p != '\0'; ++p) {
        *p = (char)tolower((unsigned char)*p);
    }
    for (int i = 0; i < count; ++i) {
        if (strcmp(lower, choices[i]) == 0) {
            return i;
        }
    }
    return -1;
}
