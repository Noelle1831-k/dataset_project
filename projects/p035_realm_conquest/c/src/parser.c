#include "app.h"

static const char *TERRAINS[] = {"plain", "forest", "hill"};
static const int FACTORS[] = {1, 2, 3};

int parse_int(const char *token, int *out) {
    if (token == NULL || token[0] == '\0') {
        return 0;
    }
    int start = 0;
    int sign = 1;
    if (token[0] == '+' || token[0] == '-') {
        start = 1;
        if (token[0] == '-') {
            sign = -1;
        }
    }
    if (token[start] == '\0') {
        return 0;
    }
    long long value = 0;
    for (int i = start; token[i] != '\0'; i += 1) {
        if (!isdigit((unsigned char)token[i])) {
            return 0;
        }
        value = value * 10 + (token[i] - '0');
        if (value > 1000000000LL) {
            return 0;
        }
    }
    *out = (int)(value * sign);
    return 1;
}

int parse_terrain(const char *token) {
    for (int i = 0; i < 3; i += 1) {
        if (strcmp(token, TERRAINS[i]) == 0) {
            return i;
        }
    }
    return -1;
}

const char *terrain_name(int index) {
    if (index >= 0 && index < 3) {
        return TERRAINS[index];
    }
    return "plain";
}

int terrain_factor(int index) {
    if (index >= 0 && index < 3) {
        return FACTORS[index];
    }
    return 1;
}

int parse_owner(const char *token) {
    int value = -1;
    if (!parse_int(token, &value)) {
        return -1;
    }
    if (value < 0 || value > 2) {
        return -1;
    }
    return value;
}

bool valid_name(const char *name) {
    size_t length = strlen(name);
    if (length == 0 || length > 20) {
        return false;
    }
    for (size_t i = 0; i < length; i += 1) {
        if (!isalnum((unsigned char)name[i]) && name[i] != '_' && name[i] != '-') {
            return false;
        }
    }
    return true;
}

void print_err(const char *code) {
    printf("ERR %s\n", code);
}
