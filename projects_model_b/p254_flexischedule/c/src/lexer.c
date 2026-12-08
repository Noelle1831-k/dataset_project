#include "common.h"

static const char *const COMMANDS[] = {"REGISTER", "UPDATE", "REMOVE", "ROLLBACK",
    "FILTER", "LEADERBOARD", "REPORT", "EXIT", "QUIT"};

static bool command_ok(const char *command) {
    for (size_t i = 0; i < sizeof(COMMANDS) / sizeof(COMMANDS[0]); ++i) {
        if (strcmp(command, COMMANDS[i]) == 0) return true;
    }
    return false;
}

static bool key_allowed(const char *command, const char *key) {
    if (strcmp(command, "REGISTER") == 0 || strcmp(command, "UPDATE") == 0) {
        return strcmp(key, "id") == 0 || strcmp(key, "title") == 0 ||
               strcmp(key, "priority") == 0 || strcmp(key, "duration") == 0 ||
               strcmp(key, "window") == 0 || strcmp(key, "category") == 0 ||
               strcmp(key, "status") == 0;
    }
    if (strcmp(command, "REMOVE") == 0) return strcmp(key, "id") == 0;
    if (strcmp(command, "ROLLBACK") == 0) return strcmp(key, "steps") == 0;
    if (strcmp(command, "FILTER") == 0) {
        return strcmp(key, "category") == 0 || strcmp(key, "status") == 0 ||
               strcmp(key, "priority") == 0 || strcmp(key, "priority_min") == 0 ||
               strcmp(key, "priority_max") == 0 || strcmp(key, "window") == 0 ||
               strcmp(key, "min_slack") == 0;
    }
    if (strcmp(command, "LEADERBOARD") == 0) {
        return strcmp(key, "metric") == 0 || strcmp(key, "k") == 0 ||
               strcmp(key, "category") == 0 || strcmp(key, "status") == 0;
    }
    return false;
}

static bool copy_field(char *target, size_t capacity, const char *source) {
    size_t length = strlen(source);
    if (length >= capacity) return false;
    memcpy(target, source, length + 1);
    return true;
}

void lex_tokenize(const char *line, Parsed *parsed) {
    char buffer[512];
    char *token;
    memset(parsed, 0, sizeof(*parsed));
    if (!copy_field(buffer, sizeof(buffer), line)) {
        strcpy(parsed->error, "E_SYNTAX");
        return;
    }
    token = strtok(buffer, " \t\r\n");
    if (token == NULL) {
        parsed->blank = true;
        return;
    }
    copy_field(parsed->command, LEX_COMMAND, token);
    for (char *p = parsed->command; *p; ++p) *p = (char)toupper((unsigned char)*p);
    if (!command_ok(parsed->command)) {
        strcpy(parsed->error, "E_SYNTAX");
        return;
    }
    while ((token = strtok(NULL, " \t\r\n")) != NULL) {
        char *eq = strchr(token, '=');
        if (eq == NULL || eq == token || *(eq + 1) == '\0' || strchr(eq + 1, '=') != NULL ||
            parsed->pair_count >= LEX_MAX_PAIRS) {
            strcpy(parsed->error, "E_SYNTAX");
            return;
        }
        *eq = '\0';
        if (!copy_field(parsed->pairs[parsed->pair_count].key, LEX_KEY, token) ||
            !copy_field(parsed->pairs[parsed->pair_count].value, LEX_VALUE, eq + 1) ||
            !key_allowed(parsed->command, token) || lex_pair(parsed, token) != NULL) {
            strcpy(parsed->error, "E_SYNTAX");
            return;
        }
        ++parsed->pair_count;
    }
}

bool lex_parse_int(const char *text, int64_t low, int64_t high, int64_t *out) {
    int64_t value = 0;
    if (text == NULL || *text == '\0') return false;
    for (const char *p = text; *p; ++p) {
        if (!isdigit((unsigned char)*p)) return false;
        int digit = *p - '0';
        if (value > (high - digit) / 10) return false;
        value = value * 10 + digit;
    }
    if (value < low || value > high) return false;
    *out = value;
    return true;
}

bool lex_parse_window(const char *text, int *start, int *end) {
    char buffer[LEX_VALUE];
    char *dash;
    int64_t left, right;
    if (!copy_field(buffer, sizeof(buffer), text)) return false;
    dash = strchr(buffer, '-');
    if (dash == NULL || strchr(dash + 1, '-') != NULL) return false;
    *dash = '\0';
    if (!lex_parse_int(buffer, 0, 1440, &left) || !lex_parse_int(dash + 1, 0, 1440, &right) ||
        left >= right) return false;
    *start = (int)left;
    *end = (int)right;
    return true;
}

bool lex_parse_title(const char *text, char *out) {
    size_t length = text == NULL ? 0 : strlen(text);
    if (length < 1 || length >= DOM_TITLE) return false;
    for (size_t i = 0; i < length; ++i) {
        if (!(isalnum((unsigned char)text[i]) || text[i] == '_' || text[i] == '-')) return false;
    }
    memcpy(out, text, length + 1);
    return true;
}

const char *lex_pair(const Parsed *parsed, const char *key) {
    for (int i = 0; i < parsed->pair_count; ++i) {
        if (strcmp(parsed->pairs[i].key, key) == 0) return parsed->pairs[i].value;
    }
    return NULL;
}

bool lex_require(const Parsed *parsed, const char *const *keys, int count) {
    for (int i = 0; i < count; ++i) if (lex_pair(parsed, keys[i]) == NULL) return false;
    return true;
}
