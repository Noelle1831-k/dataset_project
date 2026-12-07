#include "common.h"

static const char *COLOR_NAMES[4] = {"RED", "BLUE", "GREEN", "YELLOW"};

int dom_parse_color(const char *token) {
    char upper[MAX_TOKEN];
    lex_upper(upper, token, sizeof(upper));
    for (int i = 0; i < 4; i++) {
        if (strcmp(upper, COLOR_NAMES[i]) == 0) return i;
    }
    return -1;
}

const char *dom_color_name(int code) {
    if (code >= 0 && code < 4) return COLOR_NAMES[code];
    return "?";
}

Block dom_make_block(int id, int color, int row, int col) {
    Block block = {id, color, row, col};
    return block;
}

Link dom_make_link(int first, int second, int color) {
    Link link;
    link.a = first < second ? first : second;
    link.b = first < second ? second : first;
    link.color = color;
    return link;
}

int dom_adjacent(const Block *first, const Block *second) {
    int dr = first->row - second->row;
    int dc = first->col - second->col;
    if (dr < 0) dr = -dr;
    if (dc < 0) dc = -dc;
    return dr + dc == 1;
}

int dom_in_bounds(int row, int col, int width, int height) {
    return row >= 0 && col >= 0 && row < height && col < width;
}

int dom_block_cmp(const void *left, const void *right) {
    const Block *a = (const Block *)left;
    const Block *b = (const Block *)right;
    if (a->color != b->color) return a->color - b->color;
    if (a->row != b->row) return a->row - b->row;
    if (a->col != b->col) return a->col - b->col;
    return a->id - b->id;
}

int dom_link_cmp(const void *left, const void *right) {
    const Link *a = (const Link *)left;
    const Link *b = (const Link *)right;
    if (a->a != b->a) return a->a - b->a;
    return a->b - b->b;
}
