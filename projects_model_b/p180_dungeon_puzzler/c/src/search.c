#include "common.h"

static int compare_rooms(const Room *left, const Room *right, int mode) {
    if (mode == 1) {
        if (left->reward != right->reward) {
            return left->reward > right->reward ? -1 : 1;
        }
        return strcmp(left->id, right->id);
    }
    if (mode == 2) {
        if (left->tier != right->tier) {
            return left->tier > right->tier ? -1 : 1;
        }
        if (left->reward != right->reward) {
            return left->reward > right->reward ? -1 : 1;
        }
        return strcmp(left->id, right->id);
    }
    return strcmp(left->id, right->id);
}

int srch_matches(const Room *room, const Args *args) {
    const char *state = lex_arg_str(args, "state");
    const char *tier = lex_arg_str(args, "tier");
    const char *minreward = lex_arg_str(args, "minreward");
    const char *rid = lex_arg_str(args, "id");
    if (state != NULL && strcmp(state, dom_state_name(room->state)) != 0) {
        return 0;
    }
    if (tier != NULL && room->tier != lex_arg_int(args, "tier", 0)) {
        return 0;
    }
    if (minreward != NULL && room->reward < lex_arg_int(args, "minreward", 0)) {
        return 0;
    }
    if (rid != NULL && strcmp(rid, room->id) != 0) {
        return 0;
    }
    return 1;
}

int srch_select(const GameState *game, const Args *args, Room *out, int cap) {
    const char *mode_text = lex_arg_str(args, "sort");
    const char *limit_text = lex_arg_str(args, "k");
    int mode = 0;
    int count = 0;
    if (mode_text != NULL && strcmp(mode_text, "reward") == 0) {
        mode = 1;
    } else if (mode_text != NULL && strcmp(mode_text, "tier") == 0) {
        mode = 2;
    }
    for (int i = 0; i < game->nrooms && count < cap; ++i) {
        if (srch_matches(&game->rooms[i], args)) {
            out[count] = game->rooms[i];
            count += 1;
        }
    }
    for (int i = 1; i < count; ++i) {
        Room key = out[i];
        int j = i - 1;
        while (j >= 0 && compare_rooms(&out[j], &key, mode) > 0) {
            out[j + 1] = out[j];
            j -= 1;
        }
        out[j + 1] = key;
    }
    if (limit_text != NULL) {
        const i64 limit = lex_arg_int(args, "k", 0);
        if (limit < (i64)count) {
            count = (int)limit;
        }
    }
    return count;
}
