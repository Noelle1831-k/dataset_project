#include "common.h"

static bool equals_ci(const char *left, const char *right) {
    while (*left != '\0' && *right != '\0') {
        if (tolower((unsigned char)*left) != tolower((unsigned char)*right)) {
            return false;
        }
        left++;
        right++;
    }
    return *left == '\0' && *right == '\0';
}

int dom_species(const char *raw) {
    if (equals_ci(raw, "dragon")) return 0;
    if (equals_ci(raw, "unicorn")) return 1;
    if (equals_ci(raw, "phoenix")) return 2;
    return -1;
}

int dom_skill(const char *raw) {
    if (equals_ci(raw, "power")) return 0;
    if (equals_ci(raw, "speed")) return 1;
    if (equals_ci(raw, "bond")) return 2;
    return -1;
}

const char *dom_skill_name(int code) {
    if (code == 0) return "power";
    if (code == 1) return "speed";
    if (code == 2) return "bond";
    return "-";
}

int64_t dom_clamp(int64_t value) {
    if (value < 0) return 0;
    if (value > MAX_STAT) return MAX_STAT;
    return value;
}

int64_t dom_total(const Pet *pet) {
    return pet->power + pet->speed + pet->bond;
}

int64_t dom_skill_value(const Pet *pet, int code) {
    if (code == 0) return pet->power;
    if (code == 1) return pet->speed;
    return pet->bond;
}

void dom_with_skill(const Pet *pet, int code, int64_t value, Pet *out) {
    *out = *pet;
    value = dom_clamp(value);
    if (code == 0) out->power = value;
    if (code == 1) out->speed = value;
    if (code == 2) out->bond = value;
}
