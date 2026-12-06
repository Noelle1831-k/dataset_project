#include "app.h"

const char *const MUSCLE_NAMES[MUSCLE_COUNT] = {"chest", "back", "legs", "arms", "core", "cardio"};
const char *const EQUIP_NAMES[EQUIP_COUNT] = {"none", "dumbbell", "barbell", "machine", "band"};
const char *const GOAL_NAMES[GOAL_COUNT] = {"strength", "endurance", "weightloss"};

void lines_reset(Lines *out) {
    out->count = 0;
}

void lines_add(Lines *out, const char *text) {
    if (out->count >= OUT_LINES) {
        return;
    }
    snprintf(out->lines[out->count], LINE_LEN, "%s", text);
    out->count += 1;
}

int tokenize_line(const char *line, Tokens *out) {
    char current[NAME_LEN];
    int used = 0;
    out->count = 0;
    for (size_t i = 0; i <= strlen(line); ++i) {
        char ch = line[i];
        bool edge = ch == '\0' || ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n';
        if (edge) {
            if (used > 0 && out->count < MAX_TOKEN) {
                current[used] = '\0';
                snprintf(out->tokens[out->count], NAME_LEN, "%s", current);
                out->count += 1;
            }
            used = 0;
            if (ch == '\0') {
                break;
            }
        } else if (used < NAME_LEN - 1) {
            current[used] = ch;
            used += 1;
        }
    }
    return out->count;
}

bool is_word(const char *text) {
    if (text[0] == '\0') {
        return false;
    }
    for (int i = 0; text[i] != '\0'; ++i) {
        char ch = text[i];
        bool ok = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z') ||
                  (ch >= '0' && ch <= '9') || ch == '_';
        if (!ok) {
            return false;
        }
    }
    return true;
}

bool parse_int(const char *text, int low, int high, int *out) {
    int pos = 0;
    int sign = 1;
    if (text[0] == '+' || text[0] == '-') {
        sign = text[0] == '-' ? -1 : 1;
        pos = 1;
    }
    if (text[pos] == '\0') {
        return false;
    }
    long long value = 0;
    for (; text[pos] != '\0'; ++pos) {
        char ch = text[pos];
        if (ch < '0' || ch > '9') {
            return false;
        }
        value = value * 10 + (ch - '0');
        if (value > 1000000000LL) {
            return false;
        }
    }
    value *= sign;
    if (value < low || value > high) {
        return false;
    }
    *out = (int)value;
    return true;
}

int equip_index(const char *name) {
    for (int i = 0; i < EQUIP_COUNT; ++i) {
        if (strcmp(EQUIP_NAMES[i], name) == 0) {
            return i;
        }
    }
    return -1;
}

bool parse_equip_list(const char *text, int *mask) {
    if (strcmp(text, "-") == 0) {
        *mask = 0;
        return true;
    }
    char current[NAME_LEN];
    int used = 0;
    int built = 0;
    bool any = false;
    size_t len = strlen(text);
    for (size_t i = 0; i <= len; ++i) {
        bool edge = i == len || text[i] == ',';
        if (!edge) {
            if (used < NAME_LEN - 1) {
                current[used] = text[i];
                used += 1;
            }
            continue;
        }
        current[used] = '\0';
        if (used == 0) {
            return false;
        }
        int slot = equip_index(current);
        if (slot < 0) {
            return false;
        }
        built |= 1 << slot;
        any = true;
        used = 0;
    }
    if (!any) {
        return false;
    }
    *mask = built;
    return true;
}

int muscle_rank(const char *name) {
    for (int i = 0; i < MUSCLE_COUNT; ++i) {
        if (strcmp(MUSCLE_NAMES[i], name) == 0) {
            return i;
        }
    }
    return MUSCLE_COUNT;
}
