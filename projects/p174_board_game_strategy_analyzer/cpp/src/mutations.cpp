#include "app.hpp"

static const int POWER_MAX = 10000;
static const int FROZEN_GAMES = 500;

static int clamp_power(int value) {
    if (value < 0) {
        return 0;
    }
    if (value > POWER_MAX) {
        return POWER_MAX;
    }
    return value;
}

std::string add_strategy(Store &store, History &history, const std::vector<std::string> &argv) {
    if (argv.size() != 4) {
        return "ERR ARG";
    }
    int sid = 0;
    int lane = 0;
    int power = 0;
    if (!parse_int(argv[0], sid) || !parse_int(argv[2], lane) || !parse_int(argv[3], power)) {
        return "ERR ARG";
    }
    if (!valid_name(argv[1])) {
        return "ERR ARG";
    }
    if (!in_range(sid, 1, 1000000) || !in_range(lane, 0, store.lanes - 1) || !in_range(power, 0, POWER_MAX)) {
        return "ERR ARG";
    }
    if (store.has(sid)) {
        return "ERR DUP_ID";
    }
    if (store.count() >= store.capacity) {
        return "ERR CAPACITY";
    }
    Strategy strat(sid, argv[1], lane, power);
    history.push('A', strat.snapshot());
    store.insert(strat);
    return "OK ADD " + std::to_string(sid);
}

std::string move_strategy(Store &store, History &history, const std::vector<std::string> &argv) {
    if (argv.size() != 4) {
        return "ERR ARG";
    }
    int sid = 0;
    int lane = 0;
    int delta = 0;
    int turns = 0;
    if (!parse_int(argv[0], sid)) {
        return "ERR ARG";
    }
    if (!parse_int(argv[1], lane) || !parse_int(argv[2], delta) || !parse_int(argv[3], turns)) {
        return "ERR ARG";
    }
    if (!in_range(sid, 1, 1000000)) {
        return "ERR ARG";
    }
    Strategy *strat = store.get(sid);
    if (strat == NULL) {
        return "ERR NO_ID";
    }
    if (strat->games >= FROZEN_GAMES) {
        return "ERR FROZEN";
    }
    if (!in_range(lane, 0, store.lanes - 1)) {
        return "ERR ARG";
    }
    if (!in_range(delta, -POWER_MAX, POWER_MAX) || !in_range(turns, 0, 1000)) {
        return "ERR ARG";
    }
    history.push('M', strat->snapshot());
    int source_lane = strat->lane;
    strat->lane = lane;
    strat->power = clamp_power(strat->power + delta);
    strat->turns += turns;
    strat->games += 1;
    bool won = strat->power >= 5000 && lane != source_lane;
    if (won) {
        strat->wins += 1;
    }
    std::string verdict = won ? "win" : "loss";
    return "OK MOVE " + std::to_string(sid) + " " + verdict + " " + std::to_string(strat->power);
}

std::string delete_strategy(Store &store, History &history, const std::vector<std::string> &argv) {
    if (argv.size() != 1) {
        return "ERR ARG";
    }
    int sid = 0;
    if (!parse_int(argv[0], sid)) {
        return "ERR ARG";
    }
    if (!in_range(sid, 1, 1000000)) {
        return "ERR ARG";
    }
    Strategy *strat = store.get(sid);
    if (strat == NULL) {
        return "ERR NO_ID";
    }
    history.push('D', strat->snapshot());
    store.remove(sid);
    return "OK DEL " + std::to_string(sid);
}
