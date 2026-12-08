#include "common.h"

static const char *const KIND_NAMES[4] = {
    "room", "corridor", "trap", "treasure"
};

const char *dom_kind_name(Kind kind) {
    if (kind < KIND_ROOM || kind > KIND_TREASURE) {
        return "room";
    }
    return KIND_NAMES[(int)kind];
}

bool dom_parse_kind(const char *text, Kind *kind) {
    char lowered[16];
    int index;
    if (text == NULL || strlen(text) >= sizeof(lowered)) {
        return false;
    }
    for (index = 0; text[index] != '\0'; ++index) {
        lowered[index] = (char)tolower((unsigned char)text[index]);
    }
    lowered[index] = '\0';
    for (index = 0; index < 4; ++index) {
        if (strcmp(lowered, KIND_NAMES[index]) == 0) {
            *kind = (Kind)index;
            return true;
        }
    }
    return false;
}

void dom_build_tile(Tile *tile, const char *id, Kind kind, int x, int y,
                    int value, int risk) {
    memset(tile, 0, sizeof(*tile));
    snprintf(tile->id, sizeof(tile->id), "%s", id);
    tile->kind = kind;
    tile->x = x;
    tile->y = y;
    tile->value = value;
    tile->risk = risk;
}

int dom_cost(const Tile *tile) {
    if (tile->kind == KIND_ROOM) {
        return 8;
    }
    if (tile->kind == KIND_CORRIDOR) {
        return 4;
    }
    if (tile->kind == KIND_TRAP) {
        return 6;
    }
    return 12;
}

int64_t dom_score(const Tile *tile, int links) {
    int64_t bonus = 0;
    int64_t base = (int64_t)tile->value * (100 - tile->risk) / 100;
    if (tile->kind == KIND_ROOM) {
        bonus = 20;
    } else if (tile->kind == KIND_CORRIDOR) {
        bonus = 10;
    } else if (tile->kind == KIND_TREASURE) {
        bonus = 30;
    }
    return base + bonus + (int64_t)(4 * links);
}

void dom_label(const Tile *tile, int links, char *out, size_t cap) {
    snprintf(out, cap, "%s kind=%s value=%d risk=%d score=%" PRId64
             " links=%d", tile->id, dom_kind_name(tile->kind), tile->value,
             tile->risk, dom_score(tile, links), links);
}
