#include "app.h"

const char *KIND_NAMES[4] = {"GRUNT", "SWARM", "BRUTE", "ELITE"};
char g_error[24] = "";

void set_error(const char *code) {
    size_t length = strlen(code);
    if (length >= sizeof(g_error)) {
        length = sizeof(g_error) - 1;
    }
    memcpy(g_error, code, length);
    g_error[length] = '\0';
}

const char *get_error(void) {
    return g_error;
}

static int is_space_char(char ch) {
    return ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n';
}

int tokenize_line(const char *line, char tokens[MAX_TOKENS][MAX_TOKEN], int max_tokens) {
    const char *cursor = line;
    int count = 0;
    while (*cursor != '\0' && count < max_tokens) {
        while (*cursor != '\0' && is_space_char(*cursor)) {
            cursor += 1;
        }
        if (*cursor == '\0') {
            break;
        }
        int length = 0;
        while (*cursor != '\0' && !is_space_char(*cursor)) {
            if (length < MAX_TOKEN - 1) {
                tokens[count][length] = *cursor;
                length += 1;
            }
            cursor += 1;
        }
        tokens[count][length] = '\0';
        count += 1;
    }
    return count;
}

static int digit_value(char ch) {
    if (ch >= '0' && ch <= '9') {
        return (int)(ch - '0');
    }
    return -1;
}

int parse_int(const char *text, int low, int high, const char *code, int *out) {
    if (text == NULL || text[0] == '\0') {
        set_error(code);
        return 0;
    }
    const char *cursor = text;
    int negative = 0;
    if (*cursor == '+' || *cursor == '-') {
        negative = (*cursor == '-');
        cursor += 1;
    }
    if (*cursor == '\0') {
        set_error(code);
        return 0;
    }
    long long value = 0;
    while (*cursor != '\0') {
        int digit = digit_value(*cursor);
        if (digit < 0) {
            set_error(code);
            return 0;
        }
        value = value * 10 + digit;
        if (value > 2000000000LL) {
            set_error(code);
            return 0;
        }
        cursor += 1;
    }
    if (negative) {
        value = -value;
    }
    if (value < low || value > high) {
        set_error(code);
        return 0;
    }
    *out = (int)value;
    return 1;
}

static int id_char_ok(char ch) {
    if (ch >= 'a' && ch <= 'z') {
        return 1;
    }
    if (ch >= 'A' && ch <= 'Z') {
        return 1;
    }
    if (ch >= '0' && ch <= '9') {
        return 1;
    }
    return ch == '_' || ch == '-';
}

int parse_id(const char *text, char *out) {
    size_t length = strlen(text);
    if (length == 0 || length > ID_LIMIT) {
        set_error("ARGS");
        return 0;
    }
    size_t index = 0;
    while (index < length) {
        if (!id_char_ok(text[index])) {
            set_error("ARGS");
            return 0;
        }
        out[index] = text[index];
        index += 1;
    }
    out[length] = '\0';
    return 1;
}

int parse_kind(const char *text, char *out) {
    int index = 0;
    while (index < 4) {
        if (strcmp(text, KIND_NAMES[index]) == 0) {
            strcpy(out, KIND_NAMES[index]);
            return 1;
        }
        index += 1;
    }
    set_error("KIND");
    return 0;
}

int is_known_verb(const char *verb) {
    if (strcmp(verb, "INIT") == 0) {
        return 1;
    }
    if (strcmp(verb, "SPAWN") == 0) {
        return 1;
    }
    if (strcmp(verb, "ATTACK") == 0) {
        return 1;
    }
    if (strcmp(verb, "TICK") == 0) {
        return 1;
    }
    if (strcmp(verb, "UNDO") == 0) {
        return 1;
    }
    if (strcmp(verb, "LIST") == 0) {
        return 1;
    }
    if (strcmp(verb, "STATS") == 0) {
        return 1;
    }
    return strcmp(verb, "QUIT") == 0;
}
