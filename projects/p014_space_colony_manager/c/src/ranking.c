#include "app.h"

long long structure_output(const Colony *colony, const Structure *item) {
    long long base = 0;
    long long bonus = 0;
    if (item->kind == KIND_LAB) {
        base = 2;
    } else if (item->kind == KIND_MINE) {
        base = 2;
    } else if (item->kind == KIND_REACTOR) {
        base = 3;
    } else if (item->kind == KIND_FARM) {
        base = 3;
    }
    if (strcmp(colony->planet, "MARS") == 0 && item->kind == KIND_MINE) {
        bonus = 2;
    } else if (strcmp(colony->planet, "EUROPA") == 0 && item->kind == KIND_LAB) {
        bonus = 2;
    } else if (strcmp(colony->planet, "TITAN") == 0 && item->kind == KIND_REACTOR) {
        bonus = 2;
    }
    return (base + bonus) * item->level;
}

static int ranks_before(const Colony *colony, const Structure *left, const Structure *right) {
    if (left->level != right->level) {
        return left->level > right->level;
    }
    long long left_output = structure_output(colony, left);
    long long right_output = structure_output(colony, right);
    if (left_output != right_output) {
        return left_output > right_output;
    }
    return left->id < right->id;
}

int rank_structures(const Colony *colony, int kind, Structure out[MAX_STRUCTURES]) {
    int count = filter_structures(colony, kind, out);
    for (int index = 1; index < count; index += 1) {
        Structure key = out[index];
        int position = index - 1;
        while (position >= 0 && ranks_before(colony, &key, &out[position])) {
            out[position + 1] = out[position];
            position -= 1;
        }
        out[position + 1] = key;
    }
    return count;
}
