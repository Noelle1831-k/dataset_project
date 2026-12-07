#include "common.h"

static bool is_space(char ch) {
    return isspace((unsigned char)ch) != 0;
}

static bool known_command(const char *name) {
    static const char *const commands[] = {
        "REGISTER", "UPDATE", "REMOVE", "ROLLBACK", "FILTER", "LEADERBOARD",
        "INSPECT", "EXIT", "QUIT"};
    size_t index;
    for (index = 0; index < sizeof(commands) / sizeof(commands[0]); ++index) {
        if (strcmp(name, commands[index]) == 0) {
            return true;
        }
    }
    return false;
}

void lex_parse(const char *line, Command *command) {
    const char *cursor = line;
    char token[VALUE_CAP * 2];
    size_t length = 0;
    size_t index;
    command->ok = false;
    command->error[0] = '\0';
    command->args.count = 0;
    while (is_space(*cursor)) {
        ++cursor;
    }
    if (*cursor == '\0') {
        strcpy(command->error, "EMPTY");
        return;
    }
    while (*cursor != '\0' && !is_space(*cursor) && length + 1 < sizeof(token)) {
        token[length++] = *cursor++;
    }
    token[length] = '\0';
    if (length >= NAME_CAP) {
        strcpy(command->error, "SYNTAX");
        return;
    }
    for (index = 0; index < length; ++index) {
        command->name[index] = (char)toupper((unsigned char)token[index]);
    }
    command->name[length] = '\0';
    if (!known_command(command->name)) {
        strcpy(command->error, "COMMAND");
        return;
    }
    while (true) {
        const char *equal;
        size_t value_length;
        while (is_space(*cursor)) {
            ++cursor;
        }
        if (*cursor == '\0') {
            break;
        }
        length = 0;
        while (*cursor != '\0' && !is_space(*cursor) && length + 1 < sizeof(token)) {
            token[length++] = *cursor++;
        }
        token[length] = '\0';
        if (length >= sizeof(token) - 1 || command->args.count >= MAX_ARGS) {
            strcpy(command->error, "SYNTAX");
            return;
        }
        equal = strchr(token, '=');
        if (equal == NULL || equal == token || equal[1] == '\0') {
            strcpy(command->error, "SYNTAX");
            return;
        }
        value_length = (size_t)(token + length - equal - 1);
        if ((size_t)(equal - token) >= KEY_CAP || value_length >= VALUE_CAP) {
            strcpy(command->error, "SYNTAX");
            return;
        }
        Pair *pair = &command->args.items[command->args.count];
        pair->key[0] = '\0';
        for (index = 0; index < (size_t)(equal - token); ++index) {
            pair->key[index] = (char)tolower((unsigned char)token[index]);
        }
        pair->key[equal - token] = '\0';
        memcpy(pair->value, equal + 1, value_length);
        pair->value[value_length] = '\0';
        if (lex_has(&command->args, pair->key)) {
            strcpy(command->error, "SYNTAX");
            return;
        }
        command->args.count += 1;
    }
    command->ok = true;
}

bool lex_has(const ArgMap *args, const char *key) {
    size_t index;
    for (index = 0; index < args->count; ++index) {
        if (strcmp(args->items[index].key, key) == 0) {
            return true;
        }
    }
    return false;
}

const char *lex_get(const ArgMap *args, const char *key) {
    size_t index;
    for (index = 0; index < args->count; ++index) {
        if (strcmp(args->items[index].key, key) == 0) {
            return args->items[index].value;
        }
    }
    return NULL;
}

bool lex_exact(const ArgMap *args, const char *const names[], size_t count) {
    size_t index;
    if (args->count != count) {
        return false;
    }
    for (index = 0; index < count; ++index) {
        if (!lex_has(args, names[index])) {
            return false;
        }
    }
    return true;
}

static bool lex_code(const char *raw, size_t limit) {
    size_t index;
    size_t length;
    if (raw == NULL) {
        return false;
    }
    length = strlen(raw);
    if (length == 0 || length > limit) {
        return false;
    }
    for (index = 0; index < length; ++index) {
        char ch = raw[index];
        bool letter = (ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z');
        bool digit = ch >= '0' && ch <= '9';
        if (!letter && !digit && ch != '_' && ch != '-') {
            return false;
        }
    }
    return true;
}

bool lex_id(const char *raw) {
    return lex_code(raw, 12);
}

bool lex_agent(const char *raw) {
    return lex_code(raw, 10);
}

bool lex_int(const char *raw, int64_t *value) {
    size_t index;
    size_t length;
    if (raw == NULL) {
        return false;
    }
    length = strlen(raw);
    if (length == 0 || length > 9) {
        return false;
    }
    for (index = 0; index < length; ++index) {
        if (raw[index] < '0' || raw[index] > '9') {
            return false;
        }
    }
    *value = (int64_t)strtoll(raw, NULL, 10);
    return true;
}

bool lex_priority(const char *raw, int *value) {
    int64_t decoded;
    if (!lex_int(raw, &decoded) || decoded < 1 || decoded > 5) {
        return false;
    }
    *value = (int)decoded;
    return true;
}

bool lex_category(const char *raw) {
    return raw != NULL && (strcmp(raw, "billing") == 0 || strcmp(raw, "technical") == 0 ||
        strcmp(raw, "account") == 0 || strcmp(raw, "feature") == 0 || strcmp(raw, "other") == 0);
}

bool lex_status(const char *raw) {
    return raw != NULL && (strcmp(raw, "OPEN") == 0 || strcmp(raw, "WORKING") == 0 ||
        strcmp(raw, "ESCALATED") == 0 || strcmp(raw, "RESOLVED") == 0 ||
        strcmp(raw, "CLOSED") == 0);
}
