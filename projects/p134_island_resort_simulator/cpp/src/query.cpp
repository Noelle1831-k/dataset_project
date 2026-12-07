#include "app.hpp"
#include <iostream>

void report_facility(const State &state, long long fid) {
    int idx = find_facility(state, fid);
    if (idx < 0) {
        std::cout << "ERR NOTFOUND\n";
        return;
    }
    const Facility &f = state.facilities[idx];
    std::cout << "FAC " << f.fid << " " << f.kind << " " << f.size << " " << f.appeal
              << " " << f.capacity << " " << f.income << " " << f.upkeep << "\n";
}

void report_guest(const State &state, long long gid) {
    int idx = find_guest(state, gid);
    if (idx < 0) {
        std::cout << "ERR NOTFOUND\n";
        return;
    }
    const Guest &g = state.guests[idx];
    long long avg = average(g.happy_sum, g.stayed);
    std::cout << "GUEST " << g.gid << " " << g.party << " " << g.pref << " " << g.nights
              << " " << g.stayed << " " << (g.active ? 1 : 0) << " " << g.spent
              << " " << avg << "\n";
}

void report_stats(const State &state) {
    long long cap = total_capacity(state);
    long long appeal = total_appeal(state);
    int act = active_count(state);
    long long occupied = occupied_party(state);
    long long net = state.revenue_total - state.upkeep_total;
    long long avg = average(state.happy_total, state.stayed_total);
    std::cout << "STATS " << state.day << " " << state.capital << " " << state.facilities.size()
              << " " << cap << " " << appeal << " " << act << " " << occupied << " "
              << state.revenue_total << " " << state.upkeep_total << " " << net << " " << avg << "\n";
}

void cmd_report(State &state, const std::vector<std::string> &tokens) {
    if (tokens.size() < 2) {
        std::cout << "ERR SYNTAX\n";
        return;
    }
    if (tokens[1] == "STATS") {
        if (tokens.size() != 2) {
            std::cout << "ERR SYNTAX\n";
        } else {
            report_stats(state);
        }
        return;
    }
    if (tokens.size() != 3) {
        std::cout << "ERR SYNTAX\n";
        return;
    }
    long long value = 0;
    if (tokens[1] == "FAC") {
        if (!parse_int(tokens[2], 1, 9999, value)) {
            std::cout << "ERR ARG\n";
        } else {
            report_facility(state, value);
        }
    } else if (tokens[1] == "GUEST") {
        if (!parse_int(tokens[2], 1, 9999, value)) {
            std::cout << "ERR ARG\n";
        } else {
            report_guest(state, value);
        }
    } else {
        std::cout << "ERR SYNTAX\n";
    }
}
