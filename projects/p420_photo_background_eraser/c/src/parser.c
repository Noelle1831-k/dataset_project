#include "app.h"

static int app_is_space(char ch) {
    if (ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n') {
        return 1;
    }
    if (ch == '\v' || ch == '\f') {
        return 1;
    }
    return 0;
}

void text_append(char *out, size_t cap, const char *piece) {
    size_t used = strlen(out);
    size_t room = 0;
    if (used + 1 >= cap) {
        return;
    }
    room = cap - used - 1;
    strncat(out, piece, room);
}

int app_parse_int(const char *token, long long *out) {
    size_t pos = 0;
    long long sign = 1;
    long long value = 0;
    if (token == NULL || token[0] == '\0') {
        return 0;
    }
    if (token[0] == '-' || token[0] == '+') {
        if (token[0] == '-') {
            sign = -1;
        }
        pos = 1;
    }
    if (token[pos] == '\0') {
        return 0;
    }
    while (token[pos] != '\0') {
        char ch = token[pos];
        if (ch < '0' || ch > '9') {
            return 0;
        }
        value = value * 10 + (long long)(ch - '0');
        if (value > APP_INT_LIMIT) {
            return 0;
        }
        pos += 1;
    }
    *out = sign * value;
    return 1;
}

int app_in_range(long long value, long long low, long long high) {
    if (value < low) {
        return 0;
    }
    return value <= high;
}

int app_capacity_ok(int width, int height) {
    if (!app_in_range(width, 1, APP_MAX_DIM)) {
        return 0;
    }
    if (!app_in_range(height, 1, APP_MAX_DIM)) {
        return 0;
    }
    return (long long)width * (long long)height <= (long long)APP_MAX_CELLS;
}

int app_is_command(const char *name) {
    static const char *names[8] = {"INIT", "SET", "RECT", "FLOOD", "CROP", "UNDO", "QUERY", "QUIT"};
    int i = 0;
    while (i < 8) {
        if (strcmp(name, names[i]) == 0) {
            return 1;
        }
        i += 1;
    }
    return 0;
}

int app_fixed_arity(const char *name) {
    if (strcmp(name, "INIT") == 0) {
        return 2;
    }
    if (strcmp(name, "SET") == 0) {
        return 3;
    }
    if (strcmp(name, "RECT") == 0) {
        return 5;
    }
    if (strcmp(name, "FLOOD") == 0) {
        return 3;
    }
    if (strcmp(name, "CROP") == 0) {
        return 4;
    }
    return 0;
}

static ParsedLine app_error_line(const char *code) {
    ParsedLine out;
    memset(&out, 0, sizeof(out));
    out.kind = APP_KIND_ERR;
    strncpy(out.code, code, sizeof(out.code) - 1);
    return out;
}

ParsedLine app_parse_line(char *raw) {
    ParsedLine out;
    char *cursor = raw;
    int count = 0;
    int too_many = 0;
    int arity = 0;
    long long value = 0;
    int i = 0;
    memset(&out, 0, sizeof(out));
    out.kind = APP_KIND_SKIP;
    while (*cursor != '\0' && app_is_space(*cursor)) {
        cursor += 1;
    }
    if (*cursor == '\0' || *cursor == '#') {
        return out;
    }
    while (*cursor != '\0') {
        if (count >= APP_MAX_WORDS) {
            too_many = 1;
            break;
        }
        out.words[count] = cursor;
        count += 1;
        while (*cursor != '\0' && !app_is_space(*cursor)) {
            cursor += 1;
        }
        if (*cursor != '\0') {
            *cursor = '\0';
            cursor += 1;
        }
        while (*cursor != '\0' && app_is_space(*cursor)) {
            cursor += 1;
        }
    }
    if (too_many || count == 0) {
        return app_error_line("BAD_ARGS");
    }
    strncpy(out.cmd, out.words[0], sizeof(out.cmd) - 1);
    for (i = 0; out.cmd[i] != '\0'; i += 1) {
        if (out.cmd[i] >= 'a' && out.cmd[i] <= 'z') {
            out.cmd[i] = (char)(out.cmd[i] - 'a' + 'A');
        }
    }
    if (!app_is_command(out.cmd)) {
        return app_error_line("UNKNOWN_CMD");
    }
    arity = count - 1;
    if (strcmp(out.cmd, "QUIT") == 0) {
        if (arity != 0) {
            return app_error_line("BAD_ARGS");
        }
        out.kind = APP_KIND_QUIT;
        return out;
    }
    if (strcmp(out.cmd, "QUERY") == 0) {
        if (arity < 1 || arity > 2) {
            return app_error_line("BAD_ARGS");
        }
        out.kind = APP_KIND_CALL;
        out.nwords = arity;
        return out;
    }
    if (arity != app_fixed_arity(out.cmd)) {
        return app_error_line("BAD_ARGS");
    }
    for (i = 0; i < arity; i += 1) {
        if (!app_parse_int(out.words[i + 1], &value)) {
            return app_error_line("BAD_ARGS");
        }
        out.nums[i] = (int)value;
    }
    out.nnums = arity;
    out.kind = APP_KIND_CALL;
    return out;
}
