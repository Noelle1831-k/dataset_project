#include "app.h"

void store_init(State *state) {
    state->grid = 0;
    state->count = 0;
    state->undo_count = 0;
    state->undo_head = 0;
}

int find_index(const State *state, const char *target) {
    int index = 0;
    while (index < state->count) {
        if (strcmp(state->shapes[index].id, target) == 0) {
            return index;
        }
        index += 1;
    }
    return -1;
}

long long area_of(const Shape *item) {
    long long width = (long long)item->w;
    long long height = (long long)item->h;
    return width * height;
}

bool bbox_contains(const Shape *item, int x, int y, int w, int h) {
    if (item->x < x || item->y < y) {
        return false;
    }
    if (item->x + item->w > x + w) {
        return false;
    }
    if (item->y + item->h > y + h) {
        return false;
    }
    return true;
}

bool boxes_overlap(const Shape *first, const Shape *second) {
    int left = first->x > second->x ? first->x : second->x;
    int right = (first->x + first->w < second->x + second->w)
                    ? first->x + first->w
                    : second->x + second->w;
    int top;
    int bottom;
    if (right - left <= 0) {
        return false;
    }
    top = first->y > second->y ? first->y : second->y;
    bottom = (first->y + first->h < second->y + second->h)
                 ? first->y + first->h
                 : second->y + second->h;
    if (bottom - top <= 0) {
        return false;
    }
    return true;
}
