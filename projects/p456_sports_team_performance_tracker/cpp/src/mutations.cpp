#include "app.hpp"

std::string check_stats(const std::vector<std::string> &args, std::size_t start, int values[4]) {
    if (args.size() - start != 4) {
        return "ERR USAGE";
    }
    long long parsed[4];
    for (std::size_t i = 0; i < 4; i += 1) {
        if (!parse_int(args[start + i], parsed[i])) {
            return "ERR BAD_ARG";
        }
    }
    int goals = static_cast<int>(parsed[0]);
    int assists = static_cast<int>(parsed[1]);
    int shots = static_cast<int>(parsed[2]);
    int poss = static_cast<int>(parsed[3]);
    if (goals < 0 || goals > STAT_MAX) {
        return "ERR BAD_STAT";
    }
    if (assists < 0 || assists > STAT_MAX) {
        return "ERR BAD_STAT";
    }
    if (shots < 0 || shots > STAT_MAX) {
        return "ERR BAD_STAT";
    }
    if (poss < 0 || poss > POSS_MAX) {
        return "ERR BAD_POSS";
    }
    values[0] = goals;
    values[1] = assists;
    values[2] = shots;
    values[3] = poss;
    return "";
}

std::string apply_team(Store &st, History &hist, const std::vector<std::string> &args) {
    if (args.size() != 2) {
        return "ERR USAGE";
    }
    const std::string &tid = args[0];
    const std::string &name = args[1];
    if (!valid_id(tid)) {
        return "ERR BAD_ID";
    }
    if (!valid_name(name)) {
        return "ERR BAD_NAME";
    }
    if (st.find_team(tid) != nullptr) {
        return "ERR DUP_TEAM";
    }
    if (!st.add_team(tid, name)) {
        return "ERR CAPACITY";
    }
    HistoryEntry entry;
    entry.kind = "team";
    entry.tid = tid;
    entry.gid = "";
    entry.goals = 0;
    entry.assists = 0;
    entry.shots = 0;
    entry.poss = 0;
    hist.record(entry);
    return "OK TEAM " + tid;
}

std::string apply_game(Store &st, History &hist, const std::vector<std::string> &args) {
    if (args.size() != 6) {
        return "ERR USAGE";
    }
    const std::string &gid = args[0];
    const std::string &tid = args[1];
    if (!valid_id(gid)) {
        return "ERR BAD_ID";
    }
    if (!valid_id(tid)) {
        return "ERR BAD_ID";
    }
    int values[4];
    std::string code = check_stats(args, 2, values);
    if (!code.empty()) {
        return code;
    }
    if (st.find_team(tid) == nullptr) {
        return "ERR NO_TEAM";
    }
    if (st.find_game(gid) != nullptr) {
        return "ERR DUP_GAME";
    }
    if (!st.add_game(gid, tid, values[0], values[1], values[2], values[3])) {
        return "ERR CAPACITY";
    }
    HistoryEntry entry;
    entry.kind = "game";
    entry.tid = tid;
    entry.gid = gid;
    entry.goals = 0;
    entry.assists = 0;
    entry.shots = 0;
    entry.poss = 0;
    hist.record(entry);
    return "OK GAME " + gid;
}

std::string apply_update(Store &st, History &hist, const std::vector<std::string> &args) {
    if (args.size() != 5) {
        return "ERR USAGE";
    }
    const std::string &gid = args[0];
    if (!valid_id(gid)) {
        return "ERR BAD_ID";
    }
    int values[4];
    std::string code = check_stats(args, 1, values);
    if (!code.empty()) {
        return code;
    }
    Game *game = st.find_game(gid);
    if (game == nullptr) {
        return "ERR NO_GAME";
    }
    HistoryEntry entry;
    entry.kind = "update";
    entry.tid = game->tid;
    entry.gid = gid;
    entry.goals = game->goals;
    entry.assists = game->assists;
    entry.shots = game->shots;
    entry.poss = game->poss;
    hist.record(entry);
    game->goals = values[0];
    game->assists = values[1];
    game->shots = values[2];
    game->poss = values[3];
    return "OK UPDATE " + gid;
}

std::string apply_del(Store &st, History &hist, const std::vector<std::string> &args) {
    if (args.size() != 1) {
        return "ERR USAGE";
    }
    const std::string &gid = args[0];
    if (!valid_id(gid)) {
        return "ERR BAD_ID";
    }
    Game *game = st.find_game(gid);
    if (game == nullptr) {
        return "ERR NO_GAME";
    }
    HistoryEntry entry;
    entry.kind = "del";
    entry.tid = game->tid;
    entry.gid = gid;
    entry.goals = game->goals;
    entry.assists = game->assists;
    entry.shots = game->shots;
    entry.poss = game->poss;
    hist.record(entry);
    st.remove_game(gid);
    return "OK DEL " + gid;
}
