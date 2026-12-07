#include "common.h"

typedef struct {
    const char *name;
    size_t arity[3];
    size_t arity_count;
    const char *usage;
} CommandSpec;

static const CommandSpec kCommands[] = {
    {"REGISTER", {2, 0, 0}, 1, "REGISTER <id> <limit>"},
    {"SPEND", {2, 0, 0}, 1, "SPEND <id> <amount>"},
    {"ADJUST", {2, 0, 0}, 1, "ADJUST <id> <delta>"},
    {"REMOVE", {1, 0, 0}, 1, "REMOVE <id>"},
    {"ROLLBACK", {1, 0, 0}, 1, "ROLLBACK <steps>"},
    {"FILTER", {1, 2, 3}, 3, "FILTER <mode> [min_bps] [max_bps]"},
    {"REPORT", {0, 0, 0}, 1, "REPORT"},
    {"EXIT", {0, 0, 0}, 1, "EXIT"},
    {"QUIT", {0, 0, 0}, 1, "QUIT"},
};

#define COMMAND_COUNT (sizeof(kCommands) / sizeof(kCommands[0]))

size_t lex_split(char *line, char **tokens, size_t max_tokens) {
    size_t count = 0;
    char *cursor = line;
    while (*cursor != '\0') {
        while (*cursor != '\0' && isspace((unsigned char)*cursor) != 0) {
            cursor += 1;
        }
        if (*cursor == '\0') {
            break;
        }
        if (count < max_tokens) {
            tokens[count] = cursor;
            count += 1;
        }
        while (*cursor != '\0' && isspace((unsigned char)*cursor) == 0) {
            cursor += 1;
        }
        if (*cursor != '\0') {
            *cursor = '\0';
            cursor += 1;
        }
    }
    return count;
}

bool lex_is_id(const char *token) {
    size_t len;
    size_t index;
    char first;
    if (token == NULL) {
        return false;
    }
    len = strlen(token);
    if (len == 0 || len > MAX_ID_LEN) {
        return false;
    }
    for (index = 0; index < len; index += 1) {
        char ch = token[index];
        bool lower = ch >= 'a' && ch <= 'z';
        bool digit = ch >= '0' && ch <= '9';
        if (!lower && !digit && ch != '_') {
            return false;
        }
    }
    first = token[0];
    return (first >= 'a' && first <= 'z') || (first >= '0' && first <= '9');
}

StatusCode lex_int(const char *token, int64_t low, int64_t high, int64_t *out) {
    size_t len;
    size_t start = 0;
    size_t index;
    int64_t value = 0;
    bool negative = false;
    if (token == NULL) {
        return ST_EMPTY;
    }
    len = strlen(token);
    if (len == 0) {
        return ST_EMPTY;
    }
    if (token[0] == '+' || token[0] == '-') {
        negative = token[0] == '-';
        start = 1;
    }
    if (start >= len) {
        return ST_BAD_ARG;
    }
    for (index = start; index < len; index += 1) {
        if (token[index] < '0' || token[index] > '9') {
            return ST_BAD_ARG;
        }
    }
    if (len - start > 12) {
        return ST_BAD_ARG;
    }
    for (index = start; index < len; index += 1) {
        value = value * 10 + (int64_t)(token[index] - '0');
    }
    if (negative) {
        value = -value;
    }
    if (value < low || value > high) {
        return ST_BAD_ARG;
    }
    *out = value;
    return ST_OK;
}

static const CommandSpec *find_spec(const char *head) {
    size_t index;
    for (index = 0; index < COMMAND_COUNT; index += 1) {
        if (strcmp(kCommands[index].name, head) == 0) {
            return &kCommands[index];
        }
    }
    return NULL;
}

bool lex_known(const char *head) {
    return find_spec(head) != NULL;
}

bool lex_arity(const char *head, size_t nargs) {
    const CommandSpec *spec = find_spec(head);
    size_t index;
    if (spec == NULL) {
        return false;
    }
    for (index = 0; index < spec->arity_count; index += 1) {
        if (spec->arity[index] == nargs) {
            return true;
        }
    }
    return false;
}

const char *lex_usage(const char *head) {
    const CommandSpec *spec = find_spec(head);
    if (spec == NULL) {
        return head;
    }
    return spec->usage;
}
