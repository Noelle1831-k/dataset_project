#include "app.h"

const char *MUSCLES[5] = {"push", "pull", "legs", "core", "cardio"};
const char *EQUIPS[4] = {"none", "dumbbell", "band", "machine"};
const char *GOALS[4] = {"strength", "endurance", "weightloss", "mobility"};

void CopyStr(char *dst, size_t cap, const char *src) {
    size_t i = 0;
    if (cap == 0) {
        return;
    }
    while (src[i] != '\0' && i + 1 < cap) {
        dst[i] = src[i];
        i += 1;
    }
    dst[i] = '\0';
}

int Tokenize(const char *line, Tokens *out) {
    int count = 0;
    int length = 0;
    out->count = 0;
    for (size_t i = 0; i < TOKEN_LEN; i += 1) {
        out->item[0][i] = '\0';
    }
    while (*line != '\0') {
        char ch = *line;
        if (ch == ' ' || ch == '\t' || ch == '\r' || ch == '\n') {
            if (length > 0 && count < MAX_TOKENS) {
                out->item[count][length] = '\0';
                count += 1;
                length = 0;
            } else {
                length = 0;
            }
            line += 1;
            continue;
        }
        if (length < TOKEN_LEN - 1 && count < MAX_TOKENS) {
            out->item[count][length] = ch;
            length += 1;
        }
        line += 1;
    }
    if (length > 0 && count < MAX_TOKENS) {
        out->item[count][length] = '\0';
        count += 1;
    }
    out->count = count;
    return count;
}

int IsToken(const char *value, int limit) {
    int length = (int)strlen(value);
    if (length == 0 || length > limit) {
        return 0;
    }
    for (int i = 0; i < length; i += 1) {
        char ch = value[i];
        char low = ch;
        bool alpha;
        bool digit;
        if (ch >= 'A' && ch <= 'Z') {
            low = (char)(ch - 'A' + 'a');
        }
        alpha = low >= 'a' && low <= 'z';
        digit = ch >= '0' && ch <= '9';
        if (!alpha && !digit && ch != '_') {
            return 0;
        }
    }
    return 1;
}

int ParseInt(const char *token, int *out) {
    int length = (int)strlen(token);
    int start = 0;
    int sign = 1;
    int value = 0;
    if (length == 0 || length > 9) {
        return 0;
    }
    if (token[0] == '-') {
        sign = -1;
        start = 1;
    } else if (token[0] == '+') {
        start = 1;
    }
    if (start >= length || length - start > 9) {
        return 0;
    }
    for (int i = start; i < length; i += 1) {
        char ch = token[i];
        if (ch < '0' || ch > '9') {
            return 0;
        }
        value = value * 10 + (ch - '0');
    }
    *out = sign * value;
    return 1;
}

int ParseChoice(const char *token, const char *const *choices, int count) {
    for (int i = 0; i < count; i += 1) {
        if (strcmp(token, choices[i]) == 0) {
            return i;
        }
    }
    return -1;
}

int InRange(int value, int low, int high) {
    return value >= low && value <= high;
}

int ParseEquipList(const char *token, unsigned *mask) {
    char parts[4][TOKEN_LEN];
    int part_count = 0;
    int length = 0;
    unsigned bits = 0;
    int none_seen = 0;
    memset(parts, 0, sizeof(parts));
    for (size_t i = 0; i <= strlen(token); i += 1) {
        char ch = token[i];
        if (ch == ',' || ch == '\0') {
            if (part_count >= 4) {
                return 0;
            }
            parts[part_count][length] = '\0';
            part_count += 1;
            length = 0;
        } else if (length < TOKEN_LEN - 1) {
            parts[part_count][length] = ch;
            length += 1;
        }
    }
    if (part_count == 0) {
        return 0;
    }
    for (int i = 0; i < part_count; i += 1) {
        int idx = ParseChoice(parts[i], EQUIPS, 4);
        unsigned bit;
        if (idx < 0) {
            return 0;
        }
        if (strcmp(parts[i], "none") == 0) {
            none_seen = 1;
        }
        bit = 1u << ((unsigned)idx);
        if ((bits & bit) != 0) {
            return 0;
        }
        bits |= bit;
    }
    if (none_seen && part_count > 1) {
        return 0;
    }
    if (!none_seen) {
        bits |= 1u;
    }
    *mask = bits;
    return 1;
}
