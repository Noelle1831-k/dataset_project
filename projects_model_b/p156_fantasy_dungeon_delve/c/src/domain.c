#include "common.h"

bool dom_is_kind(const char *upper_token) {
    return strcmp(upper_token, "TRAP") == 0 || strcmp(upper_token, "PUZZLE") == 0 ||
           strcmp(upper_token, "MONSTER") == 0;
}

Kind dom_kind_of(const char *upper_token) {
    if (strcmp(upper_token, "TRAP") == 0) {
        return KIND_TRAP;
    }
    if (strcmp(upper_token, "PUZZLE") == 0) {
        return KIND_PUZZLE;
    }
    if (strcmp(upper_token, "MONSTER") == 0) {
        return KIND_MONSTER;
    }
    return KIND_NONE;
}

const char *dom_kind_name(Kind kind) {
    if (kind == KIND_TRAP) {
        return "TRAP";
    }
    if (kind == KIND_PUZZLE) {
        return "PUZZLE";
    }
    if (kind == KIND_MONSTER) {
        return "MONSTER";
    }
    return "EMPTY";
}

int64_t dom_effective_threat(const Room *room) {
    if (room->kind == KIND_TRAP) {
        return room->threat + 10;
    }
    if (room->kind == KIND_PUZZLE) {
        if (room->threat > 5) {
            return room->threat - 5;
        }
        return 0;
    }
    return room->threat + 5;
}

void dom_dungeon_init(Dungeon *dungeon, const char *ident, int depth, int64_t gold) {
    int slot = 0;
    memset(dungeon, 0, sizeof(Dungeon));
    strncpy(dungeon->ident, ident, (size_t)(NAME_CAP - 1));
    dungeon->ident[NAME_CAP - 1] = '\0';
    dungeon->depth = depth;
    dungeon->gold = gold;
    dungeon->runs = 0;
    dungeon->last_score = 0;
    dungeon->total_cleared = 0;
    for (; slot < MAX_ROOMS; slot += 1) {
        dungeon->rooms[slot].filled = false;
        dungeon->rooms[slot].kind = KIND_NONE;
        dungeon->rooms[slot].threat = 0;
        dungeon->rooms[slot].reward = 0;
    }
}

int64_t dom_filled_count(const Dungeon *dungeon) {
    int slot = 0;
    int64_t total = 0;
    for (; slot < dungeon->depth; slot += 1) {
        if (dungeon->rooms[slot].filled) {
            total += 1;
        }
    }
    return total;
}
