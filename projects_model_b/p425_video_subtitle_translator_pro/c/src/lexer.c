#include "common.h"

static bool lex_is_digit(char ch) {
    return ch >= '0' && ch <= '9';
}

static bool lex_is_alpha(char ch) {
    return (ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z');
}

static bool lex_is_alnum(char ch) {
    return lex_is_alpha(ch) || lex_is_digit(ch);
}

const char *lex_trim(char *text) {
    while (*text != '\0' && isspace((unsigned char)*text)) {
        text++;
    }
    char *end = text + strlen(text);
    while (end > text && isspace((unsigned char)end[-1])) {
        end--;
    }
    *end = '\0';
    return text;
}

bool lex_parse_uint(const char *text, int64_t maximum, int64_t *value) {
    if (text == NULL || *text == '\0' || strlen(text) > 12) {
        return false;
    }
    int64_t accumulated = 0;
    for (const char *cursor = text; *cursor != '\0'; cursor++) {
        if (!lex_is_digit(*cursor)) {
            return false;
        }
        accumulated = accumulated * 10 + (*cursor - '0');
        if (accumulated > maximum) {
            return false;
        }
    }
    *value = accumulated;
    return true;
}

bool lex_parse_id(const char *text, char *value) {
    size_t length = strlen(text);
    if (length == 0 || length > MAX_ID) {
        return false;
    }
    for (size_t index = 0; index < length; index++) {
        char ch = text[index];
        if (!(lex_is_alnum(ch) || ch == '_' || ch == '-')) {
            return false;
        }
    }
    memcpy(value, text, length + 1);
    return true;
}

bool lex_parse_lang(const char *text, char *value) {
    if (strlen(text) != 2 || text[0] < 'A' || text[0] > 'Z' ||
        text[1] < 'A' || text[1] > 'Z') {
        return false;
    }
    memcpy(value, text, 3);
    return true;
}

StatusCode lex_parse_line(char *line, Parsed *parsed) {
    memset(parsed, 0, sizeof(*parsed));
    char *start = (char *)lex_trim(line);
    if (*start == '\0') {
        return ST_OK;
    }
    char *token = strtok(start, " \t\r\n\f\v");
    if (token == NULL) {
        return ST_OK;
    }
    snprintf(parsed->command, sizeof(parsed->command), "%s", token);
    while ((token = strtok(NULL, " \t\r\n\f\v")) != NULL) {
        char *equal = strchr(token, '=');
        if (equal == NULL || strchr(equal + 1, '=') != NULL) {
            snprintf(parsed->error, sizeof(parsed->error), "SYNTAX");
            return ST_SYNTAX;
        }
        *equal = '\0';
        char *key = token;
        char *value = equal + 1;
        if (*key == '\0' || *value == '\0') {
            snprintf(parsed->error, sizeof(parsed->error), "ARG");
            return ST_BAD_ARG;
        }
        if (strlen(key) >= ARG_KEY_SIZE || strlen(value) >= ARG_VALUE_SIZE) {
            snprintf(parsed->error, sizeof(parsed->error), "ARG");
            return ST_BAD_ARG;
        }
        for (char *cursor = key; *cursor != '\0'; cursor++) {
            *cursor = (char)tolower((unsigned char)*cursor);
        }
        if (parsed->arg_count >= MAX_ARGS || parsed_get(parsed, key) != NULL) {
            snprintf(parsed->error, sizeof(parsed->error), "ARG");
            return ST_BAD_ARG;
        }
        snprintf(parsed->keys[parsed->arg_count], ARG_KEY_SIZE, "%s", key);
        snprintf(parsed->values[parsed->arg_count], ARG_VALUE_SIZE, "%s", value);
        parsed->arg_count++;
    }
    return ST_OK;
}

const char *parsed_get(const Parsed *parsed, const char *key) {
    for (int index = 0; index < parsed->arg_count; index++) {
        if (strcmp(parsed->keys[index], key) == 0) {
            return parsed->values[index];
        }
    }
    return NULL;
}

bool lex_require_keys(const Parsed *parsed, const char *const *keys, int count) {
    for (int index = 0; index < count; index++) {
        if (parsed_get(parsed, keys[index]) == NULL) {
            return false;
        }
    }
    return true;
}

bool lex_reject_extra(const Parsed *parsed, const char *const *keys, int count) {
    for (int arg = 0; arg < parsed->arg_count; arg++) {
        bool allowed = false;
        for (int index = 0; index < count; index++) {
            if (strcmp(parsed->keys[arg], keys[index]) == 0) {
                allowed = true;
                break;
            }
        }
        if (!allowed) {
            return true;
        }
    }
    return false;
}
