#include "common.h"

int lex_name(const char *raw) {
    size_t i, len;
    if (raw == NULL) return 0;
    len = strlen(raw);
    if (len < 1 || len > NAME_LEN) return 0;
    for (i = 0; i < len; ++i) {
        char c = raw[i];
        if (!(isalnum((unsigned char)c) || c == '_' || c == '-')) return 0;
    }
    return 1;
}

int lex_int(const char *raw, int low, int high, int *out) {
    int value = 0;
    size_t i;
    if (raw == NULL || raw[0] == '\0') return 0;
    for (i = 0; raw[i] != '\0'; ++i) {
        if (!isdigit((unsigned char)raw[i])) return 0;
        value = value * 10 + (raw[i] - '0');
        if (value > high) return 0;
    }
    if (value < low) return 0;
    *out = value;
    return 1;
}

int lex_parse(const char *line, Parsed *parsed) {
    char copy[LINE_LEN];
    char *token;
    size_t i;
    memset(parsed, 0, sizeof(*parsed));
    if (line == NULL || strlen(line) >= LINE_LEN) return 0;
    strcpy(copy, line);
    token = strtok(copy, " \t\r\n");
    if (token == NULL) return 0;
    strncpy(parsed->cmd, token, NAME_LEN);
    parsed->cmd[NAME_LEN] = '\0';
    for (i = 0; parsed->cmd[i]; ++i) parsed->cmd[i] = (char)toupper((unsigned char)parsed->cmd[i]);
    token = strtok(NULL, " \t\r\n");
    while (token != NULL) {
        char *eq;
        if (parsed->argc >= MAX_ARGS) return 0;
        eq = strchr(token, '=');
        if (eq == NULL || eq == token || eq[1] == '\0' || strchr(eq + 1, '=') != NULL) return 0;
        *eq = '\0';
        if (strlen(token) > NAME_LEN || strlen(eq + 1) >= sizeof(parsed->args[0].value)) return 0;
        if (lex_get(parsed, token) != NULL) return 0;
        strcpy(parsed->args[parsed->argc].key, token);
        strcpy(parsed->args[parsed->argc].value, eq + 1);
        parsed->argc++;
        token = strtok(NULL, " \t\r\n");
    }
    return 1;
}

const char *lex_get(const Parsed *parsed, const char *key) {
    int i;
    for (i = 0; i < parsed->argc; ++i) {
        if (strcmp(parsed->args[i].key, key) == 0) return parsed->args[i].value;
    }
    return NULL;
}

int lex_exact(const Parsed *parsed, const char *const *keys, int count) {
    int i;
    if (parsed->argc != count) return 0;
    for (i = 0; i < count; ++i) if (lex_get(parsed, keys[i]) == NULL) return 0;
    return 1;
}
