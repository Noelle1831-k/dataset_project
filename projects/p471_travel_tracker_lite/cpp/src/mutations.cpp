#include "app.hpp"

// State transitions: create, update and delete trip records.

static bool validate_pair(const std::string &sBudget, const std::string &sScore,
                          long long &budget, int &score, std::string &err) {
    if (!parse_bounded(sBudget, 0, MAX_BUDGET, budget)) {
        err = "BUDGET";
        return false;
    }
    long long raw_score = 0;
    if (!parse_bounded(sScore, 0, MAX_SCORE, raw_score)) {
        err = "SCORE";
        return false;
    }
    score = static_cast<int>(raw_score);
    return true;
}

std::string mut_add(Store &store, const std::vector<std::string> &args) {
    const std::string &tid = args[0];
    const std::string &dest = args[1];
    if (!valid_token(tid, ID_MAX)) {
        return "ID";
    }
    if (!valid_token(dest, DEST_MAX)) {
        return "DEST";
    }
    long long start = 0;
    long long end = 0;
    if (!parse_bounded(args[2], 0, MAX_DAY, start)) {
        return "RANGE";
    }
    if (!parse_bounded(args[3], 0, MAX_DAY, end)) {
        return "RANGE";
    }
    if (start > end) {
        return "RANGE";
    }
    long long budget = 0;
    int score = 0;
    std::string err;
    if (!validate_pair(args[4], args[5], budget, score, err)) {
        return err;
    }
    std::string act_text = args.size() == 8 ? args[7] : "-";
    bool acts_ok = false;
    std::vector<std::string> acts = parse_activities(act_text, acts_ok);
    if (!acts_ok) {
        return "ACT";
    }
    if (find_index(store, tid) >= 0) {
        return "EXISTS";
    }
    if (static_cast<int>(store.trips.size()) >= MAX_TRIPS) {
        return "CAPACITY";
    }
    hist_push(store, "ADD " + tid);
    Trip trip;
    trip.id = tid;
    trip.dest = dest;
    trip.start = static_cast<int>(start);
    trip.end = static_cast<int>(end);
    trip.budget = budget;
    trip.score = score;
    trip.acts = acts;
    add_trip(store, trip);
    return "";
}

std::string mut_upd(Store &store, const std::vector<std::string> &args) {
    const std::string &tid = args[0];
    if (!valid_token(tid, ID_MAX)) {
        return "ID";
    }
    long long budget = 0;
    int score = 0;
    std::string err;
    if (!validate_pair(args[1], args[2], budget, score, err)) {
        return err;
    }
    Trip *trip = get_trip(store, tid);
    if (trip == NULL) {
        return "MISSING";
    }
    hist_push(store, "UPD " + tid);
    trip->budget = budget;
    trip->score = score;
    return "";
}

std::string mut_del(Store &store, const std::vector<std::string> &args) {
    const std::string &tid = args[0];
    if (!valid_token(tid, ID_MAX)) {
        return "ID";
    }
    int idx = find_index(store, tid);
    if (idx < 0) {
        return "MISSING";
    }
    hist_push(store, "DEL " + tid);
    remove_at(store, idx);
    return "";
}
