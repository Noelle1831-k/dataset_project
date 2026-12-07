#include "app.h"

int valid_profile(int skill, int form, int exp, int strategy) {
    if (strategy < 0 || strategy > 3) {
        return 0;
    }
    if (skill < 0 || skill > 1000 || form < 0 || form > 1000) {
        return 0;
    }
    return exp >= 0 && exp <= 1000;
}

MutationResult add_player(Store *store, int pid, const char *name, int skill,
                          int form, int exp, int strategy) {
    MutationResult result;
    memset(&result.player, 0, sizeof(Player));
    result.ok = 0;
    result.code = "NONE";
    if (!store->initialized) {
        result.code = "NO_INIT";
        return result;
    }
    if (has_player(store, pid)) {
        result.code = "DUP_ID";
        return result;
    }
    if (!ensure_capacity(store)) {
        result.code = "CAPACITY";
        return result;
    }
    if (!valid_profile(skill, form, exp, strategy)) {
        result.code = "BAD_NUM";
        return result;
    }
    Player *player = &store->players[store->count];
    player->pid = pid;
    strncpy(player->name, name, PLAYER_NAME_SIZE - 1);
    player->name[PLAYER_NAME_SIZE - 1] = '\0';
    player->skill = skill;
    player->form = form;
    player->exp = exp;
    player->strategy = strategy;
    player->games = 0;
    player->residual = 0;
    player->actual_sum = 0;
    store->count += 1;
    result.ok = 1;
    result.player = *player;
    return result;
}

RecordResult record_result(Store *store, int pid, const char *gtype, int actual) {
    RecordResult result;
    result.ok = 0;
    result.code = "NONE";
    result.games = 0;
    result.bias = 0;
    result.score = 0;
    if (!store->initialized) {
        result.code = "NO_INIT";
        return result;
    }
    if (!is_game_type(gtype)) {
        result.code = "BAD_TYPE";
        return result;
    }
    if (actual < 0 || actual > 1000) {
        result.code = "BAD_NUM";
        return result;
    }
    Player *player = find_player(store, pid);
    if (player == NULL) {
        result.code = "NO_PLAYER";
        return result;
    }
    int baseline = predict_score(player, gtype, 1);
    player->residual += actual - baseline;
    player->games += 1;
    player->actual_sum += actual;
    result.ok = 1;
    result.games = player->games;
    result.bias = bias_of(player);
    result.score = predict_score(player, gtype, 1);
    return result;
}

int duplicate_selection(const int *ids, int count) {
    for (int index = 0; index < count; ++index) {
        for (int scan = 0; scan < index; ++scan) {
            if (ids[index] == ids[scan]) {
                return 1;
            }
        }
    }
    return 0;
}
