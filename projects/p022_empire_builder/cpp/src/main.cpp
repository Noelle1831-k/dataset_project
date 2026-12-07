#include "app.hpp"

#include <iostream>

static std::string upper_copy(const std::string &text) {
    std::string out = text;
    for (size_t i = 0; i < out.size(); ++i) {
        if (out[i] >= 'a' && out[i] <= 'z') {
            out[i] = static_cast<char>(out[i] - 32);
        }
    }
    return out;
}

static bool cmd_init(Empire &emp, History &hist,
                     const std::vector<std::string> &toks,
                     std::vector<std::string> &out) {
    if (toks.size() != 4) {
        out.push_back("ERR SYNTAX");
        return true;
    }
    long long gold = 0;
    long long food = 0;
    long long wood = 0;
    if (!parse_bounded(toks[1], 0, MAX_RESOURCE, gold)
        || !parse_bounded(toks[2], 0, MAX_RESOURCE, food)
        || !parse_bounded(toks[3], 0, MAX_RESOURCE, wood)) {
        out.push_back("ERR ARG");
        return true;
    }
    hist.clear();
    Empire fresh = new_empire(gold, food, wood);
    restore(emp, capture(fresh));
    std::string line = "INIT ok gold=" + std::to_string(emp.gold);
    line += " food=" + std::to_string(emp.food);
    line += " wood=" + std::to_string(emp.wood);
    out.push_back(line);
    return true;
}

static bool cmd_build(Empire &emp, History &hist,
                      const std::vector<std::string> &toks,
                      std::vector<std::string> &out) {
    if (toks.size() != 3) {
        out.push_back("ERR SYNTAX");
        return true;
    }
    int index = building_index(upper_copy(toks[1]));
    if (index < 0) {
        out.push_back("ERR DOMAIN");
        return true;
    }
    long long count = 0;
    if (!parse_bounded(toks[2], 1, MAX_COUNT, count)) {
        out.push_back("ERR ARG");
        return true;
    }
    if (!affordable_build(emp, index, count)) {
        out.push_back("ERR RESOURCE");
        return true;
    }
    hist.push(emp);
    out.push_back(apply_build(emp, index, count));
    return true;
}

static bool cmd_train(Empire &emp, History &hist,
                      const std::vector<std::string> &toks,
                      std::vector<std::string> &out) {
    if (toks.size() != 3) {
        out.push_back("ERR SYNTAX");
        return true;
    }
    int index = unit_index(upper_copy(toks[1]));
    if (index < 0) {
        out.push_back("ERR DOMAIN");
        return true;
    }
    long long count = 0;
    if (!parse_bounded(toks[2], 1, MAX_COUNT, count)) {
        out.push_back("ERR ARG");
        return true;
    }
    if (!affordable_train(emp, index, count)) {
        out.push_back("ERR RESOURCE");
        return true;
    }
    hist.push(emp);
    out.push_back(apply_train(emp, index, count));
    return true;
}

static bool cmd_raid(Empire &emp, History &hist,
                     const std::vector<std::string> &toks,
                     std::vector<std::string> &out) {
    if (toks.size() != 3) {
        out.push_back("ERR SYNTAX");
        return true;
    }
    std::string target;
    if (!parse_name(toks[1], target)) {
        out.push_back("ERR DOMAIN");
        return true;
    }
    long long garrison = 0;
    if (!parse_bounded(toks[2], 1, MAX_GARRISON, garrison)) {
        out.push_back("ERR ARG");
        return true;
    }
    hist.push(emp);
    out.push_back(apply_raid(emp, target, garrison));
    return true;
}

static bool cmd_tick(Empire &emp, History &hist,
                     const std::vector<std::string> &toks,
                     std::vector<std::string> &out) {
    if (toks.size() != 2) {
        out.push_back("ERR SYNTAX");
        return true;
    }
    long long ticks = 0;
    if (!parse_bounded(toks[1], 1, MAX_TICKS, ticks)) {
        out.push_back("ERR ARG");
        return true;
    }
    hist.push(emp);
    out.push_back(apply_tick(emp, ticks));
    return true;
}

static bool cmd_undo(Empire &emp, History &hist,
                     const std::vector<std::string> &toks,
                     std::vector<std::string> &out) {
    if (toks.size() != 1) {
        out.push_back("ERR SYNTAX");
        return true;
    }
    int remaining = hist.undo(emp);
    if (remaining < 0) {
        out.push_back("ERR EMPTY_HISTORY");
        return true;
    }
    out.push_back("UNDO ok depth=" + std::to_string(remaining));
    return true;
}

static bool cmd_query(Empire &emp, History &hist,
                      const std::vector<std::string> &toks,
                      std::vector<std::string> &out) {
    if (toks.size() < 2) {
        out.push_back("ERR SYNTAX");
        return true;
    }
    std::string sub = upper_copy(toks[1]);
    if (sub == "BUILDINGS" && toks.size() == 2) {
        out = query_buildings(emp);
        return true;
    }
    if (sub == "UNITS" && toks.size() == 2) {
        out = query_units(emp);
        return true;
    }
    if (sub == "RES" && toks.size() == 2) {
        out = query_resources(emp, hist.depth());
        return true;
    }
    if (sub == "TOP" && toks.size() == 3) {
        long long k = 0;
        if (!parse_bounded(toks[2], 1, 50, k)) {
            out.push_back("ERR ARG");
            return true;
        }
        out = query_top(emp, k);
        return true;
    }
    if (sub == "RANGE" && toks.size() == 4) {
        long long low = 0;
        long long high = 0;
        if (!parse_bounded(toks[2], 0, MAX_COUNT, low)
            || !parse_bounded(toks[3], 0, MAX_COUNT, high)) {
            out.push_back("ERR ARG");
            return true;
        }
        if (low > high) {
            out.push_back("ERR ARG");
            return true;
        }
        out = query_range(emp, low, high);
        return true;
    }
    out.push_back("ERR SYNTAX");
    return true;
}

static bool cmd_stats(Empire &emp, History &hist,
                      const std::vector<std::string> &toks,
                      std::vector<std::string> &out) {
    if (toks.size() != 1) {
        out.push_back("ERR SYNTAX");
        return true;
    }
    out = stats_lines(emp, hist.depth());
    return true;
}

static bool dispatch(Empire &emp, History &hist,
                     const std::vector<std::string> &toks,
                     std::vector<std::string> &out) {
    out.clear();
    std::string cmd = upper_copy(toks[0]);
    if (cmd == "QUIT") {
        return false;
    }
    if (cmd == "INIT") {
        return cmd_init(emp, hist, toks, out);
    }
    if (cmd == "BUILD") {
        return cmd_build(emp, hist, toks, out);
    }
    if (cmd == "TRAIN") {
        return cmd_train(emp, hist, toks, out);
    }
    if (cmd == "RAID") {
        return cmd_raid(emp, hist, toks, out);
    }
    if (cmd == "TICK") {
        return cmd_tick(emp, hist, toks, out);
    }
    if (cmd == "UNDO") {
        return cmd_undo(emp, hist, toks, out);
    }
    if (cmd == "QUERY") {
        return cmd_query(emp, hist, toks, out);
    }
    if (cmd == "STATS") {
        return cmd_stats(emp, hist, toks, out);
    }
    out.push_back("ERR SYNTAX");
    return true;
}

int main(void) {
    Empire emp = new_empire(0, 0, 0);
    History hist;
    std::string line;
    while (std::getline(std::cin, line)) {
        std::vector<std::string> toks = tokenize(line);
        if (toks.empty()) {
            continue;
        }
        std::vector<std::string> out;
        if (!dispatch(emp, hist, toks, out)) {
            break;
        }
        for (size_t i = 0; i < out.size(); ++i) {
            std::printf("%s\n", out[i].c_str());
        }
    }
    return 0;
}
