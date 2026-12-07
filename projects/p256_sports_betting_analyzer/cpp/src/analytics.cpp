#include "app.hpp"
using namespace std;

long long truncDiv(long long numerator, long long denominator) {
    if (denominator == 0) {
        return 0;
    }
    if (numerator >= 0) {
        return numerator / denominator;
    }
    return -((-numerator) / denominator);
}

string summarize(const State &state) {
    Counts counts = statusCounts(state);
    int settled = counts.won + counts.lost;
    long long turnover = 0;
    long long profit = 0;
    long long maxWin = 0;
    vector<Bet> closed = settledBets(state);
    for (const Bet &bet : closed) {
        turnover += bet.stake;
        profit += bet.payout - bet.stake;
        if (bet.payout > maxWin) {
            maxWin = bet.payout;
        }
    }
    long long open = openStake(state);
    long long avgStake = settled > 0 ? turnover / settled : 0;
    long long roi = turnover > 0 ? truncDiv(profit * 10000, turnover) : 0;
    long long winRate = settled > 0 ? counts.won * 10000LL / settled : 0;
    string line = "STATS " + to_string(state.bankroll) + " " + to_string(state.bets.size()) + " " +
                  to_string(counts.pending) + " " + to_string(settled) + " " +
                  to_string(counts.won) + " " + to_string(counts.lost) + " " +
                  to_string(turnover) + " " + to_string(profit) + " " + to_string(roi) + " " +
                  to_string(winRate) + " " + to_string(avgStake) + " " + to_string(open) + " " +
                  to_string(maxWin);
    return line;
}
