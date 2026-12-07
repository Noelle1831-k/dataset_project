#include "common.h"

const char *const KIND_NAMES[KIND_COUNT] = {
    "STAR", "PLANET", "MOON", "COMET", "ASTEROID", "DWARF"
};

static bool lex_upper_cmd(const char *raw, char *out, size_t size) {
    size_t i = 0;
    if (raw[0] == '\0') {
        return false;
    }
    while (raw[i] != '\0') {
        unsigned char ch = (unsigned char)raw[i];
        if (i + 1 >= size) {
            return false;
        }
        out[i] = (char)toupper(ch);
        i += 1;
    }
    out[i] = '\0';
    for (size_t j = 0; j < i; ++j) {
        if (out[j] < 'A' || out[j] > 'Z') {
            return false;
        }
    }
    return true;
}

bool lex_line(const char *line, Tokens *out, const char **err) {
    char text[MAX_TOKEN * MAX_ARGS];
    size_t len = strlen(line);
    out->cmd[0] = '\0';
    out->argc = 0;
    size_t begin = 0;
    while (begin < len && isspace((unsigned char)line[begin]) != 0) {
        begin += 1;
    }
    while (len > begin && isspace((unsigned char)line[len - 1]) != 0) {
        len -= 1;
    }
    if (begin == len) {
        return true;
    }
    if (len - begin >= sizeof(text)) {
        *err = "ERR SYNTAX";
        return false;
    }
    memcpy(text, line + begin, len - begin);
    text[len - begin] = '\0';
    char *cursor = text;
    int index = 0;
    while (true) {
        char *space = strchr(cursor, ' ');
        if (space != NULL) {
            *space = '\0';
        }
        size_t piece = strlen(cursor);
        if (piece == 0 || piece >= MAX_TOKEN) {
            *err = "ERR SYNTAX";
            return false;
        }
        if (index == 0) {
            if (!lex_upper_cmd(cursor, out->cmd, sizeof(out->cmd))) {
                *err = "ERR SYNTAX";
                return false;
            }
        } else {
            if (index >= MAX_ARGS) {
                *err = "ERR SYNTAX";
                return false;
            }
            memcpy(out->args[index - 1], cursor, piece + 1);
        }
        index += 1;
        if (space == NULL) {
            break;
        }
        cursor = space + 1;
    }
    out->argc = index - 1;
    return true;
}

bool lex_int(const char *raw, int64_t low, int64_t high, int64_t *out, const char **err) {
    size_t len = strlen(raw);
    int64_t value = 0;
    if (len == 0 || len > 12) {
        *err = "ERR BAD_VALUE";
        return false;
    }
    for (size_t i = 0; i < len; ++i) {
        if (raw[i] < '0' || raw[i] > '9') {
            *err = "ERR BAD_VALUE";
            return false;
        }
    }
    if (len > 1 && raw[0] == '0') {
        *err = "ERR BAD_VALUE";
        return false;
    }
    for (size_t i = 0; i < len; ++i) {
        value = value * 10 + (int64_t)(raw[i] - '0');
    }
    if (value < low || value > high) {
        *err = "ERR BAD_VALUE";
        return false;
    }
    *out = value;
    return true;
}

bool lex_id(const char *raw, char *out, const char **err) {
    size_t len = strlen(raw);
    if (len < 2 || len >= MAX_ID || raw[0] < 'A' || raw[0] > 'Z') {
        *err = "ERR BAD_ID";
        return false;
    }
    for (size_t i = 1; i < len; ++i) {
        char ch = raw[i];
        bool ok = (ch >= 'A' && ch <= 'Z') || (ch >= '0' && ch <= '9') || ch == '_';
        if (!ok) {
            *err = "ERR BAD_ID";
            return false;
        }
    }
    memcpy(out, raw, len + 1);
    return true;
}

bool lex_name(const char *raw, char *out, const char **err) {
    size_t len = strlen(raw);
    if (len < 1 || len >= MAX_NAME) {
        *err = "ERR BAD_NAME";
        return false;
    }
    for (size_t i = 0; i < len; ++i) {
        char ch = raw[i];
        bool ok = (ch >= 'A' && ch <= 'Z') || (ch >= 'a' && ch <= 'z') ||
                  (ch >= '0' && ch <= '9') || ch == '-' || ch == '_';
        if (!ok) {
            *err = "ERR BAD_NAME";
            return false;
        }
    }
    memcpy(out, raw, len + 1);
    return true;
}

bool lex_kind(const char *raw, char *out, const char **err) {
    char upper[MAX_KIND];
    if (!lex_upper_cmd(raw, upper, sizeof(upper))) {
        *err = "ERR BAD_KIND";
        return false;
    }
    for (int i = 0; i < KIND_COUNT; ++i) {
        if (strcmp(upper, KIND_NAMES[i]) == 0) {
            memcpy(out, upper, strlen(upper) + 1);
            return true;
        }
    }
    *err = "ERR BAD_KIND";
    return false;
}

bool lex_flag(const char *raw, int64_t *out, const char **err) {
    if (strcmp(raw, "0") == 0) {
        *out = 0;
        return true;
    }
    if (strcmp(raw, "1") == 0) {
        *out = 1;
        return true;
    }
    *err = "ERR BAD_VALUE";
    return false;
}
