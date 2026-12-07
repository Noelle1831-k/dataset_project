#include "app.h"

static const int COST_TABLE[3][3] = {
    {150, 250, 350},
    {120, 220, 320},
    {100, 180, 260},
};

int parse_int(const char *text, int *out)
{
    size_t start = 0;
    size_t index = 0;
    int negative = 0;
    long long value = 0;
    if (text == NULL || text[0] == '\0') {
        return 0;
    }
    if (text[0] == '+' || text[0] == '-') {
        negative = text[0] == '-';
        start = 1;
    }
    if (text[start] == '\0') {
        return 0;
    }
    for (index = start; text[index] != '\0'; index += 1) {
        if (text[index] < '0' || text[index] > '9') {
            return 0;
        }
        value = value * 10 + (text[index] - '0');
        if (value > 1000000000LL) {
            return 0;
        }
    }
    *out = (int) (negative ? -value : value);
    return 1;
}

int parse_id(const char *text, char *out, int cap)
{
    size_t index = 0;
    size_t length = 0;
    if (text == NULL) {
        return 0;
    }
    length = strlen(text);
    if (length < 1 || length > 12) {
        return 0;
    }
    if (cap < (int) length + 1) {
        return 0;
    }
    for (index = 0; index < length; index += 1) {
        char ch = text[index];
        int known = (ch >= 'a' && ch <= 'z') || (ch >= 'A' && ch <= 'Z');
        known = known || (ch >= '0' && ch <= '9') || ch == '_';
        if (!known) {
            return 0;
        }
    }
    memcpy(out, text, length);
    out[length] = '\0';
    return 1;
}

int weapon_lookup(const char *name, int *cost, int *base)
{
    if (strcmp(name, "pistol") == 0) {
        *cost = 1;
        *base = 18;
        return 1;
    }
    if (strcmp(name, "smg") == 0) {
        *cost = 3;
        *base = 34;
        return 1;
    }
    if (strcmp(name, "cannon") == 0) {
        *cost = 6;
        *base = 70;
        return 1;
    }
    return 0;
}

int ability_index(const char *name)
{
    if (strcmp(name, "power") == 0) {
        return 0;
    }
    if (strcmp(name, "armor") == 0) {
        return 1;
    }
    if (strcmp(name, "ammo") == 0) {
        return 2;
    }
    return -1;
}

int upgrade_cost(int ability, int rank)
{
    return COST_TABLE[ability][rank];
}

int tokenize_line(char *work, char **tokens, int cap)
{
    int count = 0;
    char *piece = strtok(work, " \t\r\n\v\f");
    while (piece != NULL && count < cap) {
        tokens[count] = piece;
        count += 1;
        piece = strtok(NULL, " \t\r\n\v\f");
    }
    return count;
}
