#include "app.hpp"
#include <iostream>

static std::vector<Snapshot> STACK;

void history_reset() {
    STACK.clear();
}

void history_push(const State &state) {
    if (STACK.size() >= 50) {
        STACK.erase(STACK.begin());
    }
    Snapshot snap = {state.capital, state.day, state.facilities, state.guests,
                     state.revenue_total, state.upkeep_total, state.happy_total, state.stayed_total};
    STACK.push_back(snap);
}

bool history_undo(State &state, int count) {
    if (count < 1 || count > static_cast<int>(STACK.size())) {
        return false;
    }
    Snapshot snap = STACK.back();
    for (int i = 0; i < count; ++i) {
        snap = STACK.back();
        STACK.pop_back();
    }
    state.capital = snap.capital;
    state.day = snap.day;
    state.facilities = snap.facilities;
    state.guests = snap.guests;
    state.revenue_total = snap.revenue_total;
    state.upkeep_total = snap.upkeep_total;
    state.happy_total = snap.happy_total;
    state.stayed_total = snap.stayed_total;
    return true;
}

void cmd_undo(State &state, const std::vector<std::string> &tokens) {
    if (tokens.size() > 2) {
        std::cout << "ERR SYNTAX\n";
        return;
    }
    long long count = 1;
    if (tokens.size() == 2 && !parse_int(tokens[1], 1, 50, count)) {
        std::cout << "ERR ARG\n";
        return;
    }
    if (!history_undo(state, static_cast<int>(count))) {
        std::cout << "ERR VOID\n";
        return;
    }
    std::cout << "OK UNDO " << count << " " << state.capital << " " << state.day << "\n";
}
