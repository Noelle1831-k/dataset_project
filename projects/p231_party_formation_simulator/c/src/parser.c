#include "app.h"

const char *ROLE_NAMES[ROLE_COUNT] = {"TANK", "HEALER", "DPS", "CASTER", "SUPPORT"};

static int is_space_char(char ch) {
    if (ch == ' ' || ch == '\t' || ch == '\n') {
        return 1;
    }
    if (ch == '\r' || ch == '\v' || ch == '\f') {
        return 1;
    }
    return 0;
}

void lines_clear(Lines *out) {
    out->count = 0;
}

void lines_push(Lines *out, const char *text) {
    if (out->count >= MAX_LINES) {
        return;
    }
    strcpy(out->lines[out->count], text);
    out->count += 1;
}

void tokenize(const char *line, Tokens *out) {
    out->count = 0;
    size_t i = 0;
    while (line[i] != '\0') {
        while (line[i] != '\0' && is_space_char(line[i])) {
            i += 1;
        }
        if (line[i] == '\0') {
            break;
        }
        if (out->count >= MAX_TOKENS) {
            break;
        }
        int len = 0;
        char *slot = out->items[out->count];
        while (line[i] != '\0' && !is_space_char(line[i])) {
            if (len < TOKEN_CHARS - 1) {
                slot[len] = line[i];
                len += 1;
            }
            i += 1;
        }
        slot[len] = '\0';
        out->count += 1;
    }
}

ParseInt parse_integer(const char *token) {
    ParseInt out;
    out.ok = false;
    out.value = 0;
    size_t len = strlen(token);
    if (len == 0) {
        return out;
    }
    int sign = 1;
    size_t start = 0;
    if (token[0] == '-') {
        sign = -1;
        start = 1;
    } else if (token[0] == '+') {
        start = 1;
    }
    if (start >= len) {
        return out;
    }
    int value = 0;
    size_t i = start;
    while (i < len) {
        char ch = token[i];
        if (ch < '0' || ch > '9') {
            return out;
        }
        value = value * 10 + (ch - '0');
        if (value > INT_LIMIT) {
            return out;
        }
        i += 1;
    }
    out.ok = true;
    out.value = sign * value;
    return out;
}

bool valid_id(const char *token) {
    size_t len = strlen(token);
    if (len < 1 || len > ID_LIMIT) {
        return false;
    }
    for (size_t i = 0; i < len; i += 1) {
        char ch = token[i];
        bool digit = ch >= '0' && ch <= '9';
        bool upper = ch >= 'A' && ch <= 'Z';
        bool lower = ch >= 'a' && ch <= 'z';
        if (!(digit || upper || lower || ch == '_')) {
            return false;
        }
    }
    return true;
}

bool valid_name(const char *token) {
    size_t len = strlen(token);
    if (len < 1 || len > NAME_LIMIT) {
        return false;
    }
    for (size_t i = 0; i < len; i += 1) {
        int code = (int)token[i];
        if (code < 33 || code > 126) {
            return false;
        }
    }
    return true;
}

bool valid_role(const char *token) {
    for (int i = 0; i < ROLE_COUNT; i += 1) {
        if (strcmp(token, ROLE_NAMES[i]) == 0) {
            return true;
        }
    }
    return false;
}

int role_index(const char *token) {
    for (int i = 0; i < ROLE_COUNT; i += 1) {
        if (strcmp(token, ROLE_NAMES[i]) == 0) {
            return i;
        }
    }
    return -1;
}

bool valid_metric(const char *token) {
    if (strcmp(token, "atk") == 0 || strcmp(token, "defn") == 0) {
        return true;
    }
    return strcmp(token, "util") == 0 || strcmp(token, "total") == 0;
}

bool valid_field(const char *token) {
    if (strcmp(token, "atk") == 0 || strcmp(token, "defn") == 0) {
        return true;
    }
    if (strcmp(token, "util") == 0 || strcmp(token, "role") == 0) {
        return true;
    }
    return strcmp(token, "name") == 0;
}

bool stat_ok(int value) {
    if (value < STAT_MIN || value > STAT_MAX) {
        return false;
    }
    return true;
}
