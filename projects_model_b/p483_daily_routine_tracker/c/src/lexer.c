#include "common.h"

static int lex_fail(char *err, const char *code) {
    if (err != NULL) {
        snprintf(err, ERR_CODE_LEN, "%s", code);
    }
    return 0;
}

static bool valid_key(const char *key) {
    if (key == NULL || key[0] == '\0') {
        return false;
    }
    if (!(isalpha((unsigned char)key[0]) || key[0] == '_')) {
        return false;
    }
    for (size_t index = 1; key[index] != '\0'; ++index) {
        if (!(isalnum((unsigned char)key[index]) || key[index] == '_')) {
            return false;
        }
    }
    return true;
}

static bool valid_entity(const char *raw) {
    if (raw == NULL || raw[0] == '\0' || strlen(raw) > 16) {
        return false;
    }
    for (size_t index = 0; raw[index] != '\0'; ++index) {
        if (!(isalnum((unsigned char)raw[index]) || raw[index] == '_' ||
              raw[index] == '-')) {
            return false;
        }
    }
    return true;
}

int lex_parse_line(const char *line, ParsedCommand *out, char *err) {
    char buffer[LINE_LIMIT + 1];
    memset(out, 0, sizeof(*out));
    if (line == NULL || strlen(line) > LINE_LIMIT) {
        return lex_fail(err, "LINE_TOO_LONG");
    }
    snprintf(buffer, sizeof(buffer), "%s", line);
    char *token = strtok(buffer, " \t\r\n");
    if (token == NULL) {
        return 1;
    }
    if (strlen(token) >= sizeof(out->command)) {
        return lex_fail(err, "SYNTAX");
    }
    snprintf(out->command, sizeof(out->command), "%s", token);
    while ((token = strtok(NULL, " \t\r\n")) != NULL) {
        if (out->count >= MAX_ARGS) {
            return lex_fail(err, "SYNTAX");
        }
        char *split = strchr(token, '=');
        if (split == NULL) {
            return lex_fail(err, "SYNTAX");
        }
        *split = '\0';
        const char *key = token;
        const char *value = split + 1;
        if (!valid_key(key)) {
            return lex_fail(err, "BAD_KEY");
        }
        if (value[0] == '\0') {
            return lex_fail(err, "BAD_VALUE");
        }
        if (strlen(value) >= ARG_VALUE_LEN || strlen(key) >= ARG_KEY_LEN) {
            return lex_fail(err, "BAD_VALUE");
        }
        for (int index = 0; index < out->count; ++index) {
            if (strcmp(out->args[index].key, key) == 0) {
                return lex_fail(err, "DUPLICATE_ARG");
            }
        }
        snprintf(out->args[out->count].key, ARG_KEY_LEN, "%s", key);
        snprintf(out->args[out->count].value, ARG_VALUE_LEN, "%s", value);
        out->count += 1;
    }
    return 1;
}

int lex_parse_int(const char *raw, int64_t low, int64_t high,
                  int64_t *out, char *err) {
    if (raw == NULL || raw[0] == '\0' || strlen(raw) > 10) {
        return lex_fail(err, "BAD_VALUE");
    }
    for (size_t index = 0; raw[index] != '\0'; ++index) {
        if (!isdigit((unsigned char)raw[index])) {
            return lex_fail(err, "BAD_VALUE");
        }
    }
    int64_t value = (int64_t)strtoll(raw, NULL, 10);
    if (value < low || value > high) {
        return lex_fail(err, "BAD_VALUE");
    }
    *out = value;
    return 1;
}

int lex_parse_id(const char *raw, char *out, char *err) {
    if (!valid_entity(raw)) {
        return lex_fail(err, "BAD_ID");
    }
    snprintf(out, 17, "%s", raw);
    return 1;
}

int lex_parse_name(const char *raw, char *out, char *err) {
    if (!valid_entity(raw)) {
        return lex_fail(err, "BAD_VALUE");
    }
    snprintf(out, 17, "%s", raw);
    return 1;
}

int lex_parse_days(const char *raw, int64_t *out, char *err) {
    const char *names[7] = {"MON", "TUE", "WED", "THU", "FRI", "SAT", "SUN"};
    int64_t mask = 0;
    const char *cursor = raw;
    if (raw == NULL || raw[0] == '\0') {
        return lex_fail(err, "BAD_DAYS");
    }
    while (true) {
        const char *comma = strchr(cursor, ',');
        size_t length = comma == NULL ? strlen(cursor) : (size_t)(comma - cursor);
        int found = -1;
        for (int index = 0; index < 7; ++index) {
            if (strlen(names[index]) == length &&
                strncmp(cursor, names[index], length) == 0) {
                found = index;
                break;
            }
        }
        if (found < 0) {
            return lex_fail(err, "BAD_DAYS");
        }
        int64_t bit = (int64_t)1 << found;
        if ((mask & bit) != 0) {
            return lex_fail(err, "BAD_DAYS");
        }
        mask |= bit;
        if (comma == NULL) {
            break;
        }
        cursor = comma + 1;
    }
    *out = mask;
    return 1;
}

const char *lex_arg(const ParsedCommand *cmd, const char *key) {
    for (int index = 0; index < cmd->count; ++index) {
        if (strcmp(cmd->args[index].key, key) == 0) {
            return cmd->args[index].value;
        }
    }
    return NULL;
}

int lex_require(const ParsedCommand *cmd, const char *const *keys, int count,
                char *err) {
    for (int index = 0; index < count; ++index) {
        if (lex_arg(cmd, keys[index]) == NULL) {
            return lex_fail(err, "MISSING_ARG");
        }
    }
    return 1;
}

int lex_reject_unknown(const ParsedCommand *cmd, const char *const *allowed,
                       int count, char *err) {
    for (int index = 0; index < cmd->count; ++index) {
        bool known = false;
        for (int slot = 0; slot < count; ++slot) {
            if (strcmp(cmd->args[index].key, allowed[slot]) == 0) {
                known = true;
                break;
            }
        }
        if (!known) {
            return lex_fail(err, "BAD_KEY");
        }
    }
    return 1;
}
