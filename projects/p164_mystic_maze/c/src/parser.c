#include "app.h"

static bool is_space(char ch) {
    return ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n';
}

void split_tokens(const char *line, Command *cmd) {
    cmd->argc = 0;
    size_t i = 0;
    size_t len = strlen(line);
    while (i < len && cmd->argc < MAX_TOKENS) {
        while (i < len && is_space(line[i])) {
            i += 1;
        }
        if (i >= len) {
            break;
        }
        size_t start = i;
        while (i < len && !is_space(line[i])) {
            i += 1;
        }
        size_t span = i - start;
        if (span >= TOKEN_LEN) {
            span = TOKEN_LEN - 1;
        }
        memcpy(cmd->argv[cmd->argc], line + start, span);
        cmd->argv[cmd->argc][span] = '\0';
        cmd->argc += 1;
    }
}

bool parse_command(Command *cmd) {
    if (cmd->argc < 1) {
        return false;
    }
    char *name = cmd->argv[0];
    size_t i = 0;
    while (name[i] != '\0') {
        if (name[i] >= 'a' && name[i] <= 'z') {
            name[i] = (char)(name[i] - 'a' + 'A');
        }
        i += 1;
    }
    return name[0] != '\0';
}

bool parse_integer(const char *text, int *value) {
    if (text == NULL || text[0] == '\0') {
        return false;
    }
    size_t pos = 0;
    int sign = 1;
    if (text[pos] == '-') {
        sign = -1;
        pos += 1;
    } else if (text[pos] == '+') {
        pos += 1;
    }
    if (text[pos] == '\0') {
        return false;
    }
    long long acc = 0;
    while (text[pos] != '\0') {
        char ch = text[pos];
        if (ch < '0' || ch > '9') {
            return false;
        }
        acc = acc * 10 + (long long)(ch - '0');
        if (acc > INT_CAP) {
            return false;
        }
        pos += 1;
    }
    *value = (int)(sign * acc);
    return true;
}

bool arity_ok(const Command *cmd, int expected) {
    if (cmd->argc - 1 != expected) {
        return false;
    }
    for (int i = 1; i < cmd->argc; ++i) {
        if (cmd->argv[i][0] == '\0') {
            return false;
        }
    }
    return true;
}

const char *arg_at(const Command *cmd, int index) {
    int slot = index + 1;
    if (slot < 1 || slot >= cmd->argc) {
        return NULL;
    }
    return cmd->argv[slot];
}

bool item_lookup(const char *text, int *slot) {
    char upper[TOKEN_LEN];
    size_t i = 0;
    while (text[i] != '\0' && i < TOKEN_LEN - 1) {
        char ch = text[i];
        if (ch >= 'a' && ch <= 'z') {
            ch = (char)(ch - 'a' + 'A');
        }
        upper[i] = ch;
        i += 1;
    }
    upper[i] = '\0';
    const char *names[ITEM_COUNT] = {"HEAL", "BLADE", "WARD"};
    for (int k = 0; k < ITEM_COUNT; ++k) {
        if (strcmp(upper, names[k]) == 0) {
            *slot = k;
            return true;
        }
    }
    return false;
}

const char *item_label(int slot) {
    const char *names[ITEM_COUNT] = {"HEAL", "BLADE", "WARD"};
    if (slot < 0 || slot >= ITEM_COUNT) {
        return "NONE";
    }
    return names[slot];
}
