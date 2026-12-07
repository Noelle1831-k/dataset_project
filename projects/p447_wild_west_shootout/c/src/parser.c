#include "app.h"

#include <ctype.h>
#include <errno.h>
#include <limits.h>

int parse_int(const char *text, int *value) {
    if (text == NULL || *text == '\0') {
        return 0;
    }
    errno = 0;
    char *end = NULL;
    long parsed = strtol(text, &end, 10);
    if (end == text || *end != '\0' || errno == ERANGE) {
        return 0;
    }
    if (parsed < INT_MIN || parsed > INT_MAX) {
        return 0;
    }
    *value = (int)parsed;
    return 1;
}

int parse_bounded(const char *text, int low, int high, int *value) {
    int parsed = 0;
    if (!parse_int(text, &parsed)) {
        return 0;
    }
    if (parsed < low || parsed > high) {
        return 0;
    }
    *value = parsed;
    return 1;
}

int parse_role(const char *text, char *role) {
    if (strcmp(text, "COWBOY") == 0 || strcmp(text, "OUTLAW") == 0 || strcmp(text, "CIVILIAN") == 0) {
        strcpy(role, text);
        return 1;
    }
    return 0;
}

int parse_mode(const char *text, char *mode) {
    if (strcmp(text, "DUEL") == 0 || strcmp(text, "RAID") == 0) {
        strcpy(mode, text);
        return 1;
    }
    return 0;
}

static const WeaponSpec WEAPONS[] = {
    {"REVOLVER", 1, 16, 30, 1, 12, 6},
    {"SHOTGUN", 2, 26, 20, 1, 8, 3},
    {"RIFLE", 1, 20, 42, 4, 20, 10},
};

static const int WEAPON_COUNT = 3;

int parse_weapon(const char *text, char *weapon) {
    int index = 0;
    for (index = 0; index < WEAPON_COUNT; index += 1) {
        if (strcmp(text, WEAPONS[index].name) == 0) {
            strcpy(weapon, text);
            return 1;
        }
    }
    return 0;
}

WeaponSpec weapon_stats(const char *name) {
    WeaponSpec empty = {"", 0, 0, 0, 0, 0, 0};
    int index = 0;
    for (index = 0; index < WEAPON_COUNT; index += 1) {
        if (strcmp(name, WEAPONS[index].name) == 0) {
            return WEAPONS[index];
        }
    }
    return empty;
}

int split_tokens(char *line, char out[][MAX_TOKEN], int max_tokens) {
    int count = 0;
    char *cursor = line;
    while (*cursor != '\0') {
        while (*cursor != '\0' && isspace((unsigned char)*cursor)) {
            cursor += 1;
        }
        if (*cursor == '\0') {
            break;
        }
        if (count >= max_tokens) {
            break;
        }
        int length = 0;
        while (*cursor != '\0' && !isspace((unsigned char)*cursor)) {
            if (length < MAX_TOKEN - 1) {
                out[count][length] = *cursor;
                length += 1;
            }
            cursor += 1;
        }
        out[count][length] = '\0';
        count += 1;
    }
    return count;
}
