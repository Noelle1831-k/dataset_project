#include "app.h"

#include <ctype.h>

Command command_blank(void) {
    Command cmd;
    memset(&cmd, 0, sizeof(cmd));
    cmd.error = NULL;
    return cmd;
}

int is_blank(const char *line) {
    for (const char *p = line; *p != '\0'; ++p) {
        if (*p != ' ' && *p != '\t' && *p != '\r' && *p != '\n') {
            return 0;
        }
    }
    return 1;
}

int tokenize(char *line, char *tokens[], int max_tokens) {
    int count = 0;
    int in_token = 0;
    char *start = NULL;
    char *p = line;
    while (1) {
        char ch = *p;
        int is_space = (ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n' || ch == '\0');
        if (is_space) {
            if (in_token) {
                *p = '\0';
                if (count < max_tokens) {
                    tokens[count] = start;
                    count += 1;
                }
                in_token = 0;
            }
            if (ch == '\0') {
                break;
            }
        } else if (!in_token) {
            start = p;
            in_token = 1;
        }
        p += 1;
    }
    return count;
}

int parse_bounded(const char *token, int low, int high, int *out) {
    if (token == NULL || token[0] == '\0') {
        return 0;
    }
    size_t start = 0;
    int negative = 0;
    if (token[0] == '+' || token[0] == '-') {
        negative = token[0] == '-';
        start = 1;
    }
    if (token[start] == '\0') {
        return 0;
    }
    long long value = 0;
    for (size_t i = start; token[i] != '\0'; ++i) {
        if (token[i] < '0' || token[i] > '9') {
            return 0;
        }
        value = value * 10 + (token[i] - '0');
        if (value > 100000000LL) {
            return 0;
        }
    }
    if (negative) {
        value = -value;
    }
    if (value < low || value > high) {
        return 0;
    }
    *out = (int)value;
    return 1;
}

int valid_id(const char *token) {
    if (token == NULL) {
        return 0;
    }
    size_t len = strlen(token);
    if (len == 0 || len > MAX_ID_LEN) {
        return 0;
    }
    for (size_t i = 0; i < len; ++i) {
        int ch = (unsigned char)token[i];
        if (!isalnum(ch) && ch != '_' && ch != '-') {
            return 0;
        }
    }
    return 1;
}

int valid_skill(const char *token) {
    if (token == NULL) {
        return 0;
    }
    size_t len = strlen(token);
    if (len == 0 || len > MAX_SKILL_LEN) {
        return 0;
    }
    for (size_t i = 0; i < len; ++i) {
        if (!isalpha((unsigned char)token[i])) {
            return 0;
        }
    }
    return 1;
}

Command parse_add(char *tokens[], int n) {
    Command cmd = command_blank();
    if (n != 5) {
        cmd.error = "ERR SYNTAX";
        return cmd;
    }
    if (!valid_id(tokens[1]) || !valid_skill(tokens[2])) {
        cmd.error = "ERR ARG";
        return cmd;
    }
    int minutes = 0;
    int priority = 0;
    if (!parse_bounded(tokens[3], 1, 1440, &minutes) ||
        !parse_bounded(tokens[4], 1, 5, &priority)) {
        cmd.error = "ERR RANGE";
        return cmd;
    }
    set_text(cmd.sid, sizeof(cmd.sid), tokens[1]);
    set_text(cmd.skill, sizeof(cmd.skill), tokens[2]);
    cmd.minutes = minutes;
    cmd.priority = priority;
    return cmd;
}

Command parse_log(char *tokens[], int n) {
    Command cmd = command_blank();
    if (n != 3) {
        cmd.error = "ERR SYNTAX";
        return cmd;
    }
    if (!valid_id(tokens[1])) {
        cmd.error = "ERR ARG";
        return cmd;
    }
    if (!parse_bounded(tokens[2], 1, 1440, &cmd.minutes)) {
        cmd.error = "ERR RANGE";
        return cmd;
    }
    set_text(cmd.sid, sizeof(cmd.sid), tokens[1]);
    return cmd;
}

Command parse_upd(char *tokens[], int n) {
    Command cmd = command_blank();
    if (n != 4) {
        cmd.error = "ERR SYNTAX";
        return cmd;
    }
    if (!valid_id(tokens[1])) {
        cmd.error = "ERR ARG";
        return cmd;
    }
    if (!parse_bounded(tokens[2], 1, 1440, &cmd.minutes) ||
        !parse_bounded(tokens[3], 1, 5, &cmd.priority)) {
        cmd.error = "ERR RANGE";
        return cmd;
    }
    set_text(cmd.sid, sizeof(cmd.sid), tokens[1]);
    return cmd;
}

Command parse_del(char *tokens[], int n) {
    Command cmd = command_blank();
    if (n != 2) {
        cmd.error = "ERR SYNTAX";
        return cmd;
    }
    if (!valid_id(tokens[1])) {
        cmd.error = "ERR ARG";
        return cmd;
    }
    set_text(cmd.sid, sizeof(cmd.sid), tokens[1]);
    return cmd;
}

Command parse_query(char *tokens[], int n) {
    Command cmd = command_blank();
    if (n == 2) {
        if (!valid_skill(tokens[1])) {
            cmd.error = "ERR ARG";
            return cmd;
        }
        set_text(cmd.skill, sizeof(cmd.skill), tokens[1]);
        cmd.value = 1;
        return cmd;
    }
    if (n == 3) {
        if (!valid_skill(tokens[1])) {
            cmd.error = "ERR ARG";
            return cmd;
        }
        if (!parse_bounded(tokens[2], 1, 5, &cmd.value)) {
            cmd.error = "ERR RANGE";
            return cmd;
        }
        set_text(cmd.skill, sizeof(cmd.skill), tokens[1]);
        return cmd;
    }
    cmd.error = "ERR SYNTAX";
    return cmd;
}

Command parse_plan(char *tokens[], int n) {
    Command cmd = command_blank();
    if (n != 2) {
        cmd.error = "ERR SYNTAX";
        return cmd;
    }
    if (!parse_bounded(tokens[1], 0, 100000, &cmd.value)) {
        cmd.error = "ERR RANGE";
        return cmd;
    }
    return cmd;
}

Command parse_rank(char *tokens[], int n) {
    Command cmd = command_blank();
    if (n != 2) {
        cmd.error = "ERR SYNTAX";
        return cmd;
    }
    if (!parse_bounded(tokens[1], 1, 100, &cmd.value)) {
        cmd.error = "ERR RANGE";
        return cmd;
    }
    return cmd;
}
