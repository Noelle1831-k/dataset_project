#include "app.hpp"

static long long total_of(const std::vector<Patient> &records) {
    long long total = 0;
    for (size_t i = 0; i < records.size(); i++) {
        total += score_of(records[i]);
    }
    return total;
}

static long long average_of(const std::vector<Patient> &records) {
    if (records.empty()) {
        return 0;
    }
    return total_of(records) / static_cast<long long>(records.size());
}

static std::vector<long long> sorted_scores(const std::vector<Patient> &records) {
    std::vector<long long> scores;
    for (size_t i = 0; i < records.size(); i++) {
        scores.push_back(score_of(records[i]));
    }
    std::sort(scores.begin(), scores.end());
    return scores;
}

static long long median_of(const std::vector<Patient> &records) {
    std::vector<long long> scores = sorted_scores(records);
    if (scores.empty()) {
        return 0;
    }
    size_t index = (scores.size() - 1) / 2;
    return scores[index];
}

static void extremes(const std::vector<Patient> &records, long long &low, long long &high) {
    std::vector<long long> scores = sorted_scores(records);
    if (scores.empty()) {
        low = 0;
        high = 0;
        return;
    }
    low = scores.front();
    high = scores.back();
}

static void tier_counts(const std::vector<Patient> &records, long long counts[4]) {
    counts[0] = 0;
    counts[1] = 0;
    counts[2] = 0;
    counts[3] = 0;
    for (size_t i = 0; i < records.size(); i++) {
        std::string letter = tier_of(score_of(records[i]));
        if (letter == "A") {
            counts[0] += 1;
        } else if (letter == "B") {
            counts[1] += 1;
        } else if (letter == "C") {
            counts[2] += 1;
        } else {
            counts[3] += 1;
        }
    }
}

static bool best_of(const std::vector<Patient> &records, Patient &out) {
    if (records.empty()) {
        return false;
    }
    std::vector<Patient> ranked = rank_order(records, "score", -1);
    out = ranked[0];
    return true;
}

static std::vector<Patient> select_plan(Store &store, const std::string &plan) {
    if (plan == "*") {
        return store_records(store);
    }
    return store_filter_plan(store, plan);
}

std::string run_stats(Store &store, const std::vector<std::string> &args) {
    if (args.size() > 1) {
        return "ERR ARGS";
    }
    std::string plan = "*";
    if (args.size() == 1) {
        plan = args[0];
        if (plan != "*" && !valid_plan(plan)) {
            return "ERR PLAN";
        }
    }
    std::vector<Patient> records = select_plan(store, plan);
    std::string out = "COUNT " + std::to_string(records.size());
    if (records.empty()) {
        out += "\nAVG_SCORE NONE\nMEDIAN_SCORE NONE\nMIN_SCORE NONE\nMAX_SCORE NONE";
        out += "\nTIERS A 0 B 0 C 0 D 0\nTOP NONE";
        return out;
    }
    long long low = 0;
    long long high = 0;
    extremes(records, low, high);
    long long counts[4];
    tier_counts(records, counts);
    out += "\nAVG_SCORE " + std::to_string(average_of(records));
    out += "\nMEDIAN_SCORE " + std::to_string(median_of(records));
    out += "\nMIN_SCORE " + std::to_string(low);
    out += "\nMAX_SCORE " + std::to_string(high);
    out += "\nTIERS A " + std::to_string(counts[0]);
    out += " B " + std::to_string(counts[1]);
    out += " C " + std::to_string(counts[2]);
    out += " D " + std::to_string(counts[3]);
    Patient top;
    best_of(records, top);
    out += "\nTOP " + top.id + " " + std::to_string(score_of(top));
    return out;
}
