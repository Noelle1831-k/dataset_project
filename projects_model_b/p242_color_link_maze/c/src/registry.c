#include "common.h"

void reg_reset(Registry *reg, int width, int height) {
    reg->width = width;
    reg->height = height;
    reg->nblocks = 0;
    reg->nlinks = 0;
}

Block *reg_find(Registry *reg, int id) {
    for (int i = 0; i < reg->nblocks; i++) {
        if (reg->blocks[i].id == id) return &reg->blocks[i];
    }
    return NULL;
}

Block *reg_find_const(const Registry *reg, int id) {
    for (int i = 0; i < reg->nblocks; i++) {
        if (reg->blocks[i].id == id) return (Block *)&reg->blocks[i];
    }
    return NULL;
}

int reg_index(const Registry *reg, int id) {
    for (int i = 0; i < reg->nblocks; i++) {
        if (reg->blocks[i].id == id) return i;
    }
    return -1;
}

int reg_occupied(const Registry *reg, int row, int col) {
    for (int i = 0; i < reg->nblocks; i++) {
        if (reg->blocks[i].row == row && reg->blocks[i].col == col) return 1;
    }
    return 0;
}

int reg_has_link(const Registry *reg, int a, int b) {
    for (int i = 0; i < reg->nlinks; i++) {
        if (reg->links[i].a == a && reg->links[i].b == b) return 1;
    }
    return 0;
}

void reg_add_block(Registry *reg, Block block) {
    if (reg->nblocks < MAX_BLOCKS) reg->blocks[reg->nblocks++] = block;
}

void reg_add_link(Registry *reg, Link link) {
    if (reg->nlinks < MAX_LINKS) reg->links[reg->nlinks++] = link;
}

void reg_color_counts(const Registry *reg, int counts[4]) {
    for (int i = 0; i < 4; i++) counts[i] = 0;
    for (int i = 0; i < reg->nblocks; i++) counts[reg->blocks[i].color]++;
}

int reg_components(const Registry *reg, int colors[], int sizes[], int cap) {
    int visited[MAX_BLOCKS] = {0};
    int groups = 0;
    for (int root = 0; root < reg->nblocks; root++) {
        if (visited[root]) continue;
        int stack[MAX_BLOCKS];
        int top = 0, size = 0;
        int color = reg->blocks[root].color;
        visited[root] = 1;
        stack[top++] = root;
        while (top > 0) {
            int current = stack[--top];
            size++;
            int id = reg->blocks[current].id;
            for (int j = 0; j < reg->nlinks; j++) {
                int other = -1;
                if (reg->links[j].a == id) other = reg->links[j].b;
                else if (reg->links[j].b == id) other = reg->links[j].a;
                if (other < 0) continue;
                int index = reg_index(reg, other);
                if (index >= 0 && !visited[index]) {
                    visited[index] = 1;
                    stack[top++] = index;
                }
            }
        }
        if (groups < cap) {
            colors[groups] = color;
            sizes[groups] = size;
        }
        groups++;
    }
    return groups;
}

void reg_degrees(const Registry *reg, int values[], int *count) {
    for (int i = 0; i < reg->nblocks; i++) values[i] = 0;
    for (int i = 0; i < reg->nlinks; i++) {
        int left = reg_index(reg, reg->links[i].a);
        int right = reg_index(reg, reg->links[i].b);
        if (left >= 0) values[left]++;
        if (right >= 0) values[right]++;
    }
    *count = reg->nblocks;
}
