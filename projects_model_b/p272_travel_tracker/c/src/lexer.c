#include "common.h"

const char *lex_status_code(StatusCode status) {
    switch (status) {
        case ST_OK: return "";
        case ST_BAD_CMD: return "BAD_CMD";
        case ST_SYNTAX: return "SYNTAX";
        case ST_DUP_FIELD: return "DUP_FIELD";
        case ST_MISSING_ARG: return "MISSING_ARG";
        case ST_BAD_ARG: return "BAD_ARG";
        case ST_BAD_INT: return "BAD_INT";
        case ST_RANGE: return "RANGE";
        case ST_EXISTS: return "EXISTS";
        case ST_NOT_FOUND: return "NOT_FOUND";
        case ST_EMPTY: return "EMPTY";
    }
    return "SYNTAX";
}

int lex_parse_int(const char *text, int64_t low, int64_t high, int64_t *out) {
    size_t start = text[0] == '-' ? 1 : 0;
    size_t i;
    int64_t value = 0;
    if (text[start] == '\0') return ST_BAD_INT;
    for (i = start; text[i] != '\0'; i++) {
        if (text[i] < '0' || text[i] > '9') return ST_BAD_INT;
        value = value * 10 + (text[i] - '0');
        if (value > INT64_C(1000000000)) return ST_RANGE;
    }
    if (start == 1) value = -value;
    if (value < low || value > high) return ST_RANGE;
    *out = value;
    return ST_OK;
}

int lex_parse_word(const char *text, size_t max_len, char *out) {
    size_t i;
    if (text[0] == '\0' || strlen(text) > max_len) return ST_BAD_ARG;
    for (i = 0; text[i] != '\0'; i++) {
        char ch = text[i];
        if (!((ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z') ||
              (ch >= '0' && ch <= '9') || ch == '_' || ch == '-')) return ST_BAD_ARG;
    }
    memcpy(out, text, strlen(text) + 1);
    return ST_OK;
}

const Field *lex_find(const Field *fields, int count, const char *key) {
    int i;
    for (i = 0; i < count; i++) if (strcmp(fields[i].key, key) == 0) return &fields[i];
    return NULL;
}

static bool known_command(const char *name) {
    static const char *const names[] = {"ADD", "UPDATE", "REMOVE", "ROLLBACK", "FILTER",
                                        "LEADERBOARD", "REPORT", "EXIT", "QUIT"};
    size_t i;
    for (i = 0; i < sizeof(names) / sizeof(names[0]); i++) if (strcmp(name, names[i]) == 0) return true;
    return false;
}

int lex_parse_line(const char *raw, Command *command) {
    char work[LINE_CAP];
    char *token;
    int i;
    size_t j;
    memset(command, 0, sizeof(*command));
    snprintf(work, sizeof(work), "%s", raw);
    token = strtok(work, " \t\r\n");
    if (token == NULL) return 0;
    snprintf(command->name, sizeof(command->name), "%s", token);
    for (j = 0; command->name[j] != '\0'; j++) command->name[j] = (char)toupper((unsigned char)command->name[j]);
    if (!known_command(command->name)) { command->error = ST_BAD_CMD; return 1; }
    token = strtok(NULL, " \t\r\n");
    while (token != NULL) {
        char *equals;
        if (command->count >= MAX_FIELDS) { command->error = ST_BAD_ARG; return 1; }
        equals = strchr(token, '=');
        if (equals == NULL || equals == token || equals[1] == '\0') { command->error = ST_SYNTAX; return 1; }
        *equals = '\0';
        for (i = 0; i < command->count; i++) {
            if (strcmp(command->fields[i].key, token) == 0) { command->error = ST_DUP_FIELD; return 1; }
        }
        snprintf(command->fields[command->count].key, FIELD_KEY_MAX + 1, "%s", token);
        snprintf(command->fields[command->count].value, FIELD_VALUE_MAX + 1, "%s", equals + 1);
        command->count++;
        token = strtok(NULL, " \t\r\n");
    }
    command->error = ST_OK;
    return 1;
}
