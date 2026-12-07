#include "common.h"

static bool lex_ascii_letter(char ch) {
    return (ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z');
}

static bool lex_ascii_digit(char ch) {
    return ch >= '0' && ch <= '9';
}

static bool lex_valid_key(const char *key) {
    size_t index;
    size_t length = strlen(key);
    if (length == 0 || length > 12) {
        return false;
    }
    for (index = 0; index < length; ++index) {
        if (!(key[index] >= 'a' && key[index] <= 'z') && key[index] != '_') {
            return false;
        }
    }
    return true;
}

int lex_parse_int(const char *raw, int64_t *value, char err[16]) {
    size_t index;
    size_t start = 0;
    int64_t number = 0;
    if (raw == NULL || raw[0] == '\0') {
        strcpy(err, "TYPE");
        return 0;
    }
    if (raw[0] == '+') {
        strcpy(err, "TYPE");
        return 0;
    }
    if (raw[0] == '-') {
        start = 1;
    }
    if (raw[start] == '\0' || strlen(raw) - start > 5) {
        strcpy(err, "TYPE");
        return 0;
    }
    for (index = start; raw[index] != '\0'; ++index) {
        if (!lex_ascii_digit(raw[index])) {
            strcpy(err, "TYPE");
            return 0;
        }
        number = number * 10 + (raw[index] - '0');
    }
    if (start == 1) {
        number = -number;
    }
    if (number < -99999 || number > 99999) {
        strcpy(err, "RANGE");
        return 0;
    }
    *value = number;
    return 1;
}

int lex_parse_line(const char *line, ParsedLine *out) {
    char copy[ARENA_MAX_LINE + 1];
    char *token;
         int count = 0;
    out->blank = true;
    out->nopts = 0;
    if (strlen(line) > ARENA_MAX_LINE) {
        return -1;
    }
    strcpy(copy, line);
    token = strtok(copy, " \t\r\n\f\v");
    if (token == NULL) {
        return 0;
    }
    if (strlen(token) >= sizeof(out->command) || strchr(token, '=') != NULL) {
        return -1;
    }
    for (count = 0; token[count] != '\0'; ++count) {
        if (!lex_ascii_letter(token[count])) {
            return -1;
        }
    }
    strcpy(out->command, token);
    for (count = 0; out->command[count] != '\0'; ++count) {
        if (out->command[count] >= 'a' && out->command[count] <= 'z') {
            out->command[count] = (char)(out->command[count] - 'a' + 'A');
        }
    }
    out->blank = false;
    count = 0;
    while ((token = strtok(NULL, " \t\r\n\f\v")) != NULL) {
        char *equal;
        char *second;
        int index;
        Option *option;
        if (count >= ARENA_MAX_TOKENS) {
            return -1;
        }
        equal = strchr(token, '=');
        if (equal == NULL) {
            return -1;
        }
        second = strchr(equal + 1, '=');
        if (second != NULL || equal == token || equal[1] == '\0') {
            return -1;
        }
        option = &out->opts[count];
        if ((size_t)(equal - token) >= sizeof(option->key) ||
            strlen(equal + 1) > ARENA_MAX_LINE) {
            return -1;
        }
        memcpy(option->key, token, (size_t)(equal - token));
        option->key[equal - token] = '\0';
        for (index = 0; option->key[index] != '\0'; ++index) {
            if (option->key[index] >= 'A' && option->key[index] <= 'Z') {
                option->key[index] = (char)(option->key[index] - 'A' + 'a');
            }
        }
        if (!lex_valid_key(option->key)) {
            return -1;
        }
        for (index = 0; index < count; ++index) {
            if (strcmp(out->opts[index].key, option->key) == 0) {
                return -1;
            }
        }
        strcpy(option->value, equal + 1);
        count += 1;
        out->nopts = count;
    }
    return 1;
}

bool lex_find_option(const ParsedLine *parsed, const char *key, const char **value) {
    int index;
    for (index = 0; index < parsed->nopts; ++index) {
        if (strcmp(parsed->opts[index].key, key) == 0) {
            *value = parsed->opts[index].value;
            return true;
        }
    }
    return false;
}

bool lex_ensure_options(const ParsedLine *parsed,
                        const char *const *allowed, int nallowed,
                        const char *const *required, int nrequired,
                        char err[16]) {
    int index;
    int inner;
    for (index = 0; index < nrequired; ++index) {
        const char *unused = NULL;
        if (!lex_find_option(parsed, required[index], &unused)) {
            strcpy(err, "ARG");
            return false;
        }
    }
    for (index = 0; index < parsed->nopts; ++index) {
        bool accepted = false;
        for (inner = 0; inner < nallowed; ++inner) {
            if (strcmp(parsed->opts[index].key, allowed[inner]) == 0) {
                accepted = true;
                break;
            }
        }
        if (!accepted) {
            strcpy(err, "ARG");
            return false;
        }
    }
    return true;
}

bool lex_read_int(const ParsedLine *parsed, const char *key,
                  int64_t low, int64_t high, int64_t *value, char err[16]) {
    const char *raw = NULL;
    if (!lex_find_option(parsed, key, &raw)) {
        strcpy(err, "ARG");
        return false;
    }
    if (!lex_parse_int(raw, value, err)) {
        return false;
    }
    if (*value < low || *value > high) {
        strcpy(err, "RANGE");
        return false;
    }
    return true;
}

bool lex_read_choice(const ParsedLine *parsed, const char *key,
                     const char *const *choices, int nchoices, bool required,
                     char *out, size_t out_size, char err[16]) {
    const char *raw = NULL;
    int index;
    if (!lex_find_option(parsed, key, &raw)) {
        if (required) {
            strcpy(err, "ARG");
            return false;
        }
        out[0] = '\0';
        return true;
    }
    for (index = 0; index < nchoices; ++index) {
        if (strcmp(raw, choices[index]) == 0) {
            snprintf(out, out_size, "%s", raw);
            return true;
        }
    }
    strcpy(err, "ARG");
    return false;
}
