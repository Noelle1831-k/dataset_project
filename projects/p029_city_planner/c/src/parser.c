#include "app.h"

const int COST[5] = {1000, 1500, 2000, 500, 100};
const int UPKEEP[5] = {10, 12, 15, 5, 2};
const char *TYPE_NAMES[5] = {"RES", "COM", "IND", "PARK", "ROAD"};

int parse_int_strict(const char *text, int *value) {
    int pos = 0;
    int sign = 1;
    long long acc = 0;
    if (text == NULL || text[0] == '\0') {
        return 0;
    }
    if (text[0] == '-') {
        sign = -1;
        pos = 1;
    } else if (text[0] == '+') {
        pos = 1;
    }
    if (text[pos] == '\0') {
        return 0;
    }
    while (text[pos] != '\0') {
        if (text[pos] < '0' || text[pos] > '9') {
            return 0;
        }
        acc = acc * 10 + (text[pos] - '0');
        if (acc > INT_MAX_VALUE) {
            return 0;
        }
        pos = pos + 1;
    }
    *value = (int)acc * sign;
    return 1;
}

int parse_type(const char *text) {
    int i = 0;
    if (text == NULL) {
        return -1;
    }
    while (i < 5) {
        if (strcmp(text, TYPE_NAMES[i]) == 0) {
            return i;
        }
        i = i + 1;
    }
    return -1;
}

int in_range(int value, int low, int high) {
    return value >= low && value <= high;
}
