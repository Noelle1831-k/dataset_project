#include "common.h"

static const char *const DIR_NAMES[4] = {"U", "R", "D", "L"};
static const int DX[4] = {0, 1, 0, -1};
static const int DY[4] = {-1, 0, 1, 0};

int dom_dir_index(const char *raw) {
    if (raw == NULL) {
        return -1;
    }
    for (int i = 0; i < 4; i++) {
        if (strcmp(raw, DIR_NAMES[i]) == 0) {
            return i;
        }
    }
    return -1;
}

const char *dom_dir_name(int index) {
    return DIR_NAMES[index % 4];
}

int dom_rotate_index(int index, int steps) {
    return (index + steps) % 4;
}

bool dom_valid_cell(int size, int x, int y) {
    return x >= 0 && x < size && y >= 0 && y < size;
}

int dom_manhattan(int ax, int ay, int bx, int by) {
    int dx = ax - bx;
    int dy = ay - by;
    if (dx < 0) {
        dx = -dx;
    }
    if (dy < 0) {
        dy = -dy;
    }
    return dx + dy;
}

const char *dom_status_name(RunStatus status) {
    if (status == RUN_COMPLETE) {
        return "COMPLETE";
    }
    if (status == RUN_STUCK) {
        return "STUCK";
    }
    return "RUNNING";
}

void dom_arrow_delta(int dir, int *dx, int *dy) {
    *dx = DX[dir % 4];
    *dy = DY[dir % 4];
}
