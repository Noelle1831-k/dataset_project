#include "common.h"

void reg_reset(Board *board, int zones) {
    memset(board, 0, sizeof(*board));
    board->zones = zones;
    board->next_seq = 1;
    board->tick = 0;
}

bool reg_initialized(const Board *board) {
    return board->zones > 0;
}

Unit *reg_find(Board *board, const char *uid) {
    for (int i = 0; i < board->count; i++) {
        Unit *unit = &board->units[i];
        if (unit->active && strcmp(unit->uid, uid) == 0) {
            return unit;
        }
    }
    return NULL;
}

ErrorCode reg_require(Board *board, const char *uid, Unit **out) {
    Unit *unit = reg_find(board, uid);
    if (unit == NULL) {
        return ERR_NOT_FOUND;
    }
    *out = unit;
    return ERR_NONE;
}

bool reg_append(Board *board, const Unit *unit) {
    if (board->count >= MAX_UNITS) {
        return false;
    }
    board->units[board->count] = *unit;
    board->count++;
    board->next_seq = unit->seq + 1;
    return true;
}

int reg_active_count(const Board *board) {
    int total = 0;
    for (int i = 0; i < board->count; i++) {
        if (board->units[i].active) {
            total++;
        }
    }
    return total;
}

int64_t reg_total_str(const Board *board, int side) {
    int64_t total = 0;
    for (int i = 0; i < board->count; i++) {
        const Unit *unit = &board->units[i];
        if (unit->active && (side < 0 || unit->side == side)) {
            total += unit->strength;
        }
    }
    return total;
}

int64_t reg_total_morale(const Board *board, int side) {
    int64_t total = 0;
    for (int i = 0; i < board->count; i++) {
        const Unit *unit = &board->units[i];
        if (unit->active && (side < 0 || unit->side == side)) {
            total += unit->morale;
        }
    }
    return total;
}

int reg_zone_count(const Board *board, int zone) {
    int total = 0;
    for (int i = 0; i < board->count; i++) {
        if (board->units[i].active && board->units[i].zone == zone) {
            total++;
        }
    }
    return total;
}

void reg_snapshot(const Board *board, Board *out) {
    *out = *board;
}

void reg_restore(Board *board, const Board *snap) {
    *board = *snap;
}
