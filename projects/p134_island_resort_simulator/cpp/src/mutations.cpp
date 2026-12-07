#include "app.hpp"
#include <iostream>

void cmd_build(State &state, const std::vector<std::string> &tokens) {
    if (!arity(tokens, 4)) {
        std::cout << "ERR SYNTAX\n";
        return;
    }
    long long fid = 0;
    long long size = 0;
    std::string kind;
    if (!parse_int(tokens[1], 1, 9999, fid) || !parse_type(tokens[2], kind) || !parse_int(tokens[3], 1, 9, size)) {
        std::cout << "ERR ARG\n";
        return;
    }
    if (state.facilities.size() >= 64) {
        std::cout << "ERR LIMIT\n";
        return;
    }
    if (find_facility(state, fid) >= 0) {
        std::cout << "ERR EXISTS\n";
        return;
    }
    Metrics metric = metrics_for(kind, static_cast<int>(size));
    if (state.capital < metric.cost) {
        std::cout << "ERR FUNDS\n";
        return;
    }
    history_push(state);
    state.capital -= metric.cost;
    Facility facility = {fid, kind, static_cast<int>(size), static_cast<int>(metric.appeal),
                         static_cast<int>(metric.capacity), static_cast<int>(metric.upkeep), 0};
    state.facilities.push_back(facility);
    std::cout << "OK BUILD " << fid << " " << metric.cost << " " << state.capital << "\n";
}

void cmd_guest(State &state, const std::vector<std::string> &tokens) {
    if (!arity(tokens, 5)) {
        std::cout << "ERR SYNTAX\n";
        return;
    }
    long long gid = 0;
    long long nights = 0;
    long long party = 0;
    std::string pref;
    if (!parse_int(tokens[1], 1, 9999, gid) || !parse_int(tokens[2], 1, 30, nights) ||
        !parse_int(tokens[3], 1, 20, party) || !parse_pref(tokens[4], pref)) {
        std::cout << "ERR ARG\n";
        return;
    }
    if (state.guests.size() >= 128) {
        std::cout << "ERR LIMIT\n";
        return;
    }
    if (find_guest(state, gid) >= 0) {
        std::cout << "ERR EXISTS\n";
        return;
    }
    long long fee = party * 50;
    if (state.capital < fee) {
        std::cout << "ERR FUNDS\n";
        return;
    }
    history_push(state);
    state.capital -= fee;
    Guest guest = {gid, static_cast<int>(party), pref, static_cast<int>(nights), 0, true, 0, 0};
    state.guests.push_back(guest);
    std::cout << "OK GUEST " << gid << " " << fee << " " << state.capital << "\n";
}

void cmd_step(State &state, const std::vector<std::string> &tokens) {
    if (!arity(tokens, 2)) {
        std::cout << "ERR SYNTAX\n";
        return;
    }
    long long days = 0;
    if (!parse_int(tokens[1], 1, 30, days)) {
        std::cout << "ERR ARG\n";
        return;
    }
    history_push(state);
    long long revenue = 0;
    long long upkeep = 0;
    for (int d = 0; d < static_cast<int>(days); ++d) {
        state.day += 1;
        long long day_revenue = 0;
        long long cap = total_capacity(state);
        long long appeal = total_appeal(state);
        long long occupied = occupied_party(state);
        for (Guest &guest : state.guests) {
            if (!guest.active) {
                continue;
            }
            long long sat = satisfaction(state, guest, cap, appeal, occupied);
            long long spend = guest.party * (50 + sat / 2);
            distribute(state, guest, spend);
            guest.spent += spend;
            guest.happy_sum += sat;
            guest.stayed += 1;
            guest.nights -= 1;
            if (guest.nights <= 0) {
                guest.active = false;
            }
            state.revenue_total += spend;
            state.happy_total += sat;
            state.stayed_total += 1;
            day_revenue += spend;
        }
        long long pay = total_upkeep(state);
        state.upkeep_total += pay;
        state.capital += day_revenue - pay;
        revenue += day_revenue;
        upkeep += pay;
    }
    int active = active_count(state);
    std::cout << "OK STEP " << days << " " << revenue << " " << upkeep << " "
              << revenue - upkeep << " " << state.capital << " " << active << "\n";
}
