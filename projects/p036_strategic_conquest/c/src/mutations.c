#include "app.h"

void cmd_init(Game *game, char *args[], int argc) {
    if (argc != 1) {
        printf("ERR SYNTAX\n");
        return;
    }
    int count = 0;
    if (!parse_int(args[0], &count)) {
        printf("ERR ARG\n");
        return;
    }
    if (count < 1 || count > MAX_TERRITORIES) {
        printf("ERR RANGE\n");
        return;
    }
    game_reset(game, count);
    history_clear(game);
    printf("OK INIT %d\n", count);
}

void cmd_claim(Game *game, char *args[], int argc) {
    if (argc != 3) {
        printf("ERR SYNTAX\n");
        return;
    }
    if (!valid_empire_name(args[0])) {
        printf("ERR ARG\n");
        return;
    }
    int tid = 0;
    int troops = 0;
    if (!parse_int(args[1], &tid) || !parse_int(args[2], &troops)) {
        printf("ERR ARG\n");
        return;
    }
    if (!game->ready) {
        printf("ERR INIT\n");
        return;
    }
    if (tid < 1 || tid > game->count) {
        printf("ERR TERR\n");
        return;
    }
    if (troops < 1 || troops > 99) {
        printf("ERR RANGE\n");
        return;
    }
    Territory *terr = &game->territories[tid - 1];
    if (terr->terrain == 4) {
        printf("ERR TERRAIN\n");
        return;
    }
    if (terr->owner != NEUTRAL) {
        printf("ERR OWNED\n");
        return;
    }
    int idx = find_empire(game, args[0]);
    long long gold = idx >= 0 ? game->empires[idx].gold : 20;
    long long cost = troops + 2 * terr->defense;
    if (gold < cost) {
        printf("ERR GOLD\n");
        return;
    }
    if (idx < 0) {
        if (game->empire_count >= MAX_EMPIRES) {
            printf("ERR RANGE\n");
            return;
        }
        idx = create_empire(game, args[0]);
    }
    history_push(game);
    game->empires[idx].gold -= cost;
    terr->owner = idx;
    terr->troops = troops;
    printf("OK CLAIM %s T%d cost=%lld gold=%lld troops=%d\n", args[0], tid, cost,
           game->empires[idx].gold, troops);
}

void cmd_move(Game *game, char *args[], int argc) {
    if (argc != 4) {
        printf("ERR SYNTAX\n");
        return;
    }
    if (!valid_empire_name(args[0])) {
        printf("ERR ARG\n");
        return;
    }
    int src_id = 0;
    int dst_id = 0;
    int troops = 0;
    if (!parse_int(args[1], &src_id) || !parse_int(args[2], &dst_id) ||
        !parse_int(args[3], &troops)) {
        printf("ERR ARG\n");
        return;
    }
    if (!game->ready) {
        printf("ERR INIT\n");
        return;
    }
    int idx = find_empire(game, args[0]);
    if (idx < 0) {
        printf("ERR EMPIRE\n");
        return;
    }
    if (src_id < 1 || src_id > game->count || dst_id < 1 || dst_id > game->count) {
        printf("ERR TERR\n");
        return;
    }
    Territory *src = &game->territories[src_id - 1];
    Territory *dst = &game->territories[dst_id - 1];
    if (src->owner != idx) {
        printf("ERR OWNER\n");
        return;
    }
    if (troops < 1 || troops > src->troops) {
        printf("ERR TROOPS\n");
        return;
    }
    if (src_id == dst_id || !adjacent(game, src_id, dst_id)) {
        printf("ERR ADJ\n");
        return;
    }
    if (dst->terrain == 4) {
        printf("ERR TERRAIN\n");
        return;
    }
    history_push(game);
    src->troops -= troops;
    if (dst->owner == NEUTRAL) {
        dst->owner = idx;
        dst->troops = troops;
        printf("OK MOVE %s T%d T%d kind=OCCUPY troops=%d\n", args[0], src_id, dst_id, troops);
        return;
    }
    if (dst->owner == idx) {
        dst->troops = clamp_int(dst->troops + troops, 0, MAX_TROOPS);
        printf("OK MOVE %s T%d T%d kind=REINFORCE troops=%d\n", args[0], src_id, dst_id, troops);
        return;
    }
    int defense = dst->troops + 2 * dst->defense;
    if (troops > defense) {
        int survivors = troops - defense;
        dst->owner = idx;
        dst->troops = clamp_int(survivors, 1, MAX_TROOPS);
        printf("OK COMBAT %s T%d T%d result=WIN survivors=%d\n", args[0], src_id, dst_id,
               dst->troops);
        return;
    }
    dst->troops = 1 > dst->troops - troops / 2 ? 1 : dst->troops - troops / 2;
    printf("OK COMBAT %s T%d T%d result=LOSE defender=%d\n", args[0], src_id, dst_id,
           dst->troops);
}

void cmd_tick(Game *game, char *args[], int argc) {
    if (argc != 1) {
        printf("ERR SYNTAX\n");
        return;
    }
    int turns = 0;
    if (!parse_int(args[0], &turns)) {
        printf("ERR ARG\n");
        return;
    }
    if (!game->ready) {
        printf("ERR INIT\n");
        return;
    }
    if (turns < 1 || turns > 500) {
        printf("ERR RANGE\n");
        return;
    }
    for (int turn = 0; turn < turns; ++turn) {
        history_push(game);
        game->tick += 1;
        for (int owner = 0; owner < game->empire_count; ++owner) {
            int income = owned_income(game, owner);
            game->empires[owner].gold += income;
            for (int t = 0; t < game->count; ++t) {
                Territory *terr = &game->territories[t];
                if (terr->owner == owner) {
                    int growth = 1 + terr->income / 3;
                    terr->troops = clamp_int(terr->troops + growth, 0, MAX_TROOPS);
                }
            }
        }
    }
    printf("OK TICK turns=%d tick=%d\n", turns, game->tick);
}

void cmd_undo(Game *game, char *args[], int argc) {
    if (argc != 1) {
        printf("ERR SYNTAX\n");
        return;
    }
    int steps = 0;
    if (!parse_int(args[0], &steps)) {
        printf("ERR ARG\n");
        return;
    }
    if (!game->ready) {
        printf("ERR INIT\n");
        return;
    }
    if (steps < 1 || steps > 500) {
        printf("ERR RANGE\n");
        return;
    }
    if (!history_undo(game, steps)) {
        printf("ERR UNDO\n");
        return;
    }
    printf("OK UNDO steps=%d tick=%d\n", steps, game->tick);
}
