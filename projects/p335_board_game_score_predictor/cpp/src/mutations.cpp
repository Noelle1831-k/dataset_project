#include "app.hpp"

bool valid_profile(int skill, int form, int exp, const std::string &strategy) {
    if (!is_strategy(strategy)) {
        return false;
    }
    if (skill < 0 || skill > 1000) {
        return false;
    }
    if (form < 0 || form > 1000) {
        return false;
    }
    return exp >= 0 && exp <= 1000;
}

MutationResult add_player(Store &store, int pid, const std::string &name,
                          int skill, int form, int exp, const std::string &strategy) {
    MutationResult result;
    result.ok = false;
    if (!store.initialized) {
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
    store.players.push_back(make_player(pid, name, skill, form, exp, strategy));
    result.ok = true;
    result.player = store.players.back();
    return result;
}

RecordResult record_result(Store &store, int pid, const std::string &gtype,
                           int actual) {
    RecordResult result;
    result.ok = false;
    result.games = 0;
    result.bias = 0;
    result.score = 0;
    if (!store.initialized) {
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
    if (player == nullptr) {
        result.code = "NO_PLAYER";
        return result;
    }
    int baseline = predict_score(*player, gtype, 1);
    player->residual += actual - baseline;
    player->games += 1;
    player->actual_sum += actual;
    result.ok = true;
    result.games = player->games;
    result.bias = bias_of(*player);
    result.score = predict_score(*player, gtype, 1);
    return result;
}

bool duplicate_selection(const std::vector<int> &ids) {
    std::vector<int> seen;
    for (size_t index = 0; index < ids.size(); ++index) {
        int pid = ids[index];
        for (size_t scan = 0; scan < seen.size(); ++scan) {
            if (seen[scan] == pid) {
                return true;
            }
        }
        seen.push_back(pid);
    }
    return false;
}
