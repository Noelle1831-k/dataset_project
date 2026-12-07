#include "app.hpp"

Match::Match() : hOdds(0), dOdds(0), aOdds(0), hForm(0), aForm(0), result("-") {}

Bet::Bet() : stake(0), odds(0), status("PENDING"), payout(0) {}

State::State() : initialized(false), initialBankroll(0), bankroll(0) {}

Counts::Counts() : pending(0), won(0), lost(0) {}

Prediction::Prediction() : pHome(0), pDraw(0), pAway(0) {}

Candidate::Candidate() : prob(0), odds(0), ev(0) {}

State newState() {
    return State();
}

Match makeMatch(const std::string &mid, const std::string &home, const std::string &away,
                int hOdds, int dOdds, int aOdds, int hForm, int aForm) {
    Match match;
    match.mid = mid;
    match.home = home;
    match.away = away;
    match.hOdds = hOdds;
    match.dOdds = dOdds;
    match.aOdds = aOdds;
    match.hForm = hForm;
    match.aForm = aForm;
    match.result = "-";
    return match;
}

Bet makeBet(const std::string &bid, const std::string &mid, const std::string &outcome,
            long long stake, int odds) {
    Bet bet;
    bet.bid = bid;
    bet.mid = mid;
    bet.outcome = outcome;
    bet.stake = stake;
    bet.odds = odds;
    bet.status = "PENDING";
    bet.payout = 0;
    return bet;
}

void appendMatch(State &state, const Match &match) {
    state.matches.push_back(match);
}

void appendBet(State &state, const Bet &bet) {
    state.bets.push_back(bet);
}
