#include "common.h"

const char *const DOM_TILES[5] = {"RUBY", "TOPAZ", "EMERALD", "AMBER", "ONYX"};
static const int64_t BASE_VALUES[5] = {9, 7, 5, 3, 1};

int dom_tile_index(const char *name) {
    int index;
    for (index = 0; index < 5; ++index) {
        if (strcmp(name, DOM_TILES[index]) == 0) {
            return index;
        }
    }
    return -1;
}

const char *dom_normalize_tile(const char *raw, int *index) {
    char name[VALUE_LEN];
    size_t cursor;
    for (cursor = 0; raw[cursor] != '\0' && cursor + 1 < sizeof(name); ++cursor) {
        name[cursor] = (char)toupper((unsigned char)raw[cursor]);
    }
    name[cursor] = '\0';
    *index = dom_tile_index(name);
    return *index < 0 ? "TILE" : NULL;
}

int64_t dom_base_points(int index) {
    if (index < 0 || index >= 5) {
        return 0;
    }
    return BASE_VALUES[index];
}

void dom_tile_text(const int counts[5], char *buffer, size_t size) {
    int index;
    size_t used = 0;
    bool any = false;
    buffer[0] = '\0';
    for (index = 0; index < 5; ++index) {
        char piece[24];
        if (counts[index] <= 0) {
            continue;
        }
        snprintf(piece, sizeof(piece), "%s%s:%d", any ? "," : "",
                 DOM_TILES[index], counts[index]);
        if (used + strlen(piece) + 1 >= size) {
            break;
        }
        strcpy(buffer + used, piece);
        used += strlen(piece);
        any = true;
    }
    if (!any) {
        strncpy(buffer, "NONE", size - 1);
        buffer[size - 1] = '\0';
    }
}

int64_t dom_adjacency_points(int tile, const Placement *items, int count) {
    int index;
    int64_t same = 0;
    for (index = 0; index < count; ++index) {
        if (items[index].tile == tile) {
            ++same;
        }
    }
    return same * 3 + (int64_t)count - same;
}

int64_t dom_pattern_points(int horizontal, int vertical) {
    int64_t bonus = horizontal >= 3 ? 8 : 0;
    bonus += vertical >= 3 ? 8 : 0;
    return bonus;
}

int64_t dom_placement_points(int tile, const Placement *items, int count,
                             int horizontal, int vertical) {
    return dom_base_points(tile) + dom_adjacency_points(tile, items, count) +
           dom_pattern_points(horizontal, vertical);
}
