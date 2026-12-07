#ifndef APP_HPP
#define APP_HPP

#include <algorithm>
#include <cstddef>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <sstream>
#include <string>
#include <utility>
#include <vector>

struct Match {
    std::string mid;
    std::string home;
    std::string away;
    int hOdds;
    int dOdds;
    int aOdds;
    int hForm;
    int aForm;
    std::string result;
    Match();
};

struct Bet {
    std::string bid;
    std::string mid;
    std::string outcome;
    long long stake;
    int odds;
    std::string status;
    long long payout;
    Bet();
};

struct State {
    bool initialized;
    long long initialBankroll;
    long long bankroll;
    std::vector<Match> matches;
    std::vector<Bet> bets;
    State();
};

struct Snapshot {
    std::string label;
    State state;
};

struct History {
    std::vector<Snapshot> entries;
    std::size_t capacity;
    History();
};

struct Counts {
    int pending;
    int won;
    int lost;
    Counts();
};

struct Prediction {
    int pHome;
    int pDraw;
    int pAway;
    Prediction();
};

struct Candidate {
    std::string out;
    int prob;
    int odds;
    int ev;
    Candidate();
};

std::vector<std::string> splitLine(const std::string &line);
bool parseIntToken(const std::string &token, long long &value);
bool positiveInt(const std::string &token, long long &value);
bool nonnegativeInt(const std::string &token, long long &value);
bool validId(const std::string &token);
bool validTeam(const std::string &token);
bool parseOutcome(const std::string &token, char &value);
bool parseOdds(const std::string &token, int &value);
bool parseForm(const std::string &token, int &value);

State newState();
Match makeMatch(const std::string &mid, const std::string &home, const std::string &away,
                int hOdds, int dOdds, int aOdds, int hForm, int aForm);
Bet makeBet(const std::string &bid, const std::string &mid, const std::string &outcome,
            long long stake, int odds);
void appendMatch(State &state, const Match &match);
void appendBet(State &state, const Bet &bet);

void pushHistory(History &history, const std::string &label, const State &snapshot);
bool popHistory(History &history, std::string &label, State &snapshot);
int historyDepth(const History &history);

bool applyInit(State &state, const std::vector<std::string> &tokens, std::string &message);
bool applyMatch(State &state, const std::vector<std::string> &tokens, std::string &message);
bool applyBet(State &state, const std::vector<std::string> &tokens, std::string &message);
bool applySettle(State &state, const std::vector<std::string> &tokens, std::string &message);

Match *findMatch(State &state, const std::string &mid);
Bet *findBet(State &state, const std::string &bid);
Counts statusCounts(const State &state);
long long openStake(const State &state);
std::vector<Bet> settledBets(const State &state);

Prediction prediction(const Match &match);
std::vector<Candidate> buildCandidates(const Prediction &values, const Match &match);
std::vector<Candidate> rankCandidates(std::vector<Candidate> candidates);
bool bestCandidate(const std::vector<Candidate> &candidates, Candidate &best);

long long truncDiv(long long numerator, long long denominator);
std::string summarize(const State &state);

#endif
