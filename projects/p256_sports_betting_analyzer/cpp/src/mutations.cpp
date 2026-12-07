#include "app.hpp"
#include <string>
#include <vector>

bool applyInit(State &state, const std::vector<std::string> &tokens, std::string &message) {
    if (tokens.size() != 2) {
        message = "ERR SYNTAX";
        return false;
    }
    if (state.initialized) {
        message = "ERR STATE";
        return false;
    }
    long long amount = 0;
    if (!positiveInt(tokens[1], amount)) {
        message = "ERR ARG";
        return false;
    }
    if (amount > 1000000000LL) {
        message = "ERR RANGE";
        return false;
    }
    state.initialized = true;
    state.initialBankroll = amount;
    state.bankroll = amount;
    message = "OK INIT " + std::to_string(amount);
    return true;
}

bool applyMatch(State &state, const std::vector<std::string> &tokens, std::string &message) {
    if (!state.initialized) {
        message = "ERR STATE";
        return false;
    }
    if (tokens.size() != 9) {
        message = "ERR SYNTAX";
        return false;
    }
    const std::string &mid = tokens[1];
    if (!validId(mid) || !validTeam(tokens[2]) || !validTeam(tokens[3])) {
        message = "ERR ARG";
        return false;
    }
    int values[3];
    int forms[2];
    for (int index = 0; index < 3; index += 1) {
        if (!parseOdds(tokens[4 + index], values[index])) {
            message = "ERR RANGE";
            return false;
        }
    }
    for (int index = 0; index < 2; index += 1) {
        if (!parseForm(tokens[7 + index], forms[index])) {
            message = "ERR RANGE";
            return false;
        }
    }
    if (findMatch(state, mid) != nullptr) {
        message = "ERR DUP";
        return false;
    }
    Match match = makeMatch(mid, tokens[2], tokens[3], values[0], values[1], values[2],
                            forms[0], forms[1]);
    appendMatch(state, match);
    message = "OK MATCH " + mid;
    return true;
}

int oddsFor(const Match &match, const std::string &outcome) {
    if (outcome == "H") {
        return match.hOdds;
    }
    if (outcome == "D") {
        return match.dOdds;
    }
    return match.aOdds;
}

bool applyBet(State &state, const std::vector<std::string> &tokens, std::string &message) {
    if (!state.initialized) {
        message = "ERR STATE";
        return false;
    }
    if (tokens.size() != 5) {
        message = "ERR SYNTAX";
        return false;
    }
    const std::string &bid = tokens[1];
    const std::string &mid = tokens[2];
    char outcome = '-';
    long long stake = 0;
    if (!validId(bid) || !validId(mid) || !parseOutcome(tokens[3], outcome) ||
        !positiveInt(tokens[4], stake)) {
        message = "ERR ARG";
        return false;
    }
    std::string choice(1, outcome);
    if (findBet(state, bid) != nullptr) {
        message = "ERR DUP";
        return false;
    }
    Match *match = findMatch(state, mid);
    if (match == nullptr) {
        message = "ERR NOTFOUND";
        return false;
    }
    if (match->result != "-") {
        message = "ERR SETTLED";
        return false;
    }
    if (stake > state.bankroll) {
        message = "ERR FUNDS";
        return false;
    }
    int odds = oddsFor(*match, choice);
    appendBet(state, makeBet(bid, mid, choice, stake, odds));
    state.bankroll -= stake;
    message = "OK BET " + bid + " " + mid + " " + choice + " " +
              std::to_string(stake) + " " + std::to_string(odds) + " " +
              std::to_string(state.bankroll);
    return true;
}

bool applySettle(State &state, const std::vector<std::string> &tokens, std::string &message) {
    if (!state.initialized) {
        message = "ERR STATE";
        return false;
    }
    if (tokens.size() != 3) {
        message = "ERR SYNTAX";
        return false;
    }
    const std::string &mid = tokens[1];
    char result = '-';
    if (!validId(mid) || !parseOutcome(tokens[2], result)) {
        message = "ERR ARG";
        return false;
    }
    Match *match = findMatch(state, mid);
    if (match == nullptr) {
        message = "ERR NOTFOUND";
        return false;
    }
    if (match->result != "-") {
        message = "ERR SETTLED";
        return false;
    }
    std::string choice(1, result);
    int settled = 0;
    int wins = 0;
    for (Bet &bet : state.bets) {
        if (bet.mid != mid || bet.status != "PENDING") {
            continue;
        }
        settled += 1;
        if (bet.outcome == choice) {
            wins += 1;
            bet.status = "WON";
            bet.payout = bet.stake * bet.odds / 100;
            state.bankroll += bet.payout;
        } else {
            bet.status = "LOST";
            bet.payout = 0;
        }
    }
    match->result = choice;
    message = "OK SETTLE " + mid + " " + choice + " " + std::to_string(settled) + " " +
              std::to_string(wins) + " " + std::to_string(state.bankroll);
    return true;
}
