#include "app.hpp"

Match *findMatch(State &state, const std::string &mid) {
    for (Match &match : state.matches) {
        if (match.mid == mid) {
            return &match;
        }
    }
    return nullptr;
}

Bet *findBet(State &state, const std::string &bid) {
    for (Bet &bet : state.bets) {
        if (bet.bid == bid) {
            return &bet;
        }
    }
    return nullptr;
}

Counts statusCounts(const State &state) {
    Counts counts;
    for (const Bet &bet : state.bets) {
        if (bet.status == "PENDING") {
            counts.pending += 1;
        } else if (bet.status == "WON") {
            counts.won += 1;
        } else {
            counts.lost += 1;
        }
    }
    return counts;
}

long long openStake(const State &state) {
    long long total = 0;
    for (const Bet &bet : state.bets) {
        if (bet.status == "PENDING") {
            total += bet.stake;
        }
    }
    return total;
}

std::vector<Bet> settledBets(const State &state) {
    std::vector<Bet> result;
    for (const Bet &bet : state.bets) {
        if (bet.status != "PENDING") {
            result.push_back(bet);
        }
    }
    return result;
}
