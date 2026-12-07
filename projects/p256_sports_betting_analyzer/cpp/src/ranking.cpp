#include "app.hpp"
using namespace std;

Prediction prediction(const Match &match) {
    long long rawHome = 100000000LL / match.hOdds;
    long long rawDraw = 100000000LL / match.dOdds;
    long long rawAway = 100000000LL / match.aOdds;
    long long weightHome = rawHome * 2 + match.hForm * 100LL;
    long long weightDraw = rawDraw * 3;
    long long weightAway = rawAway * 2 + match.aForm * 100LL;
    long long total = weightHome + weightDraw + weightAway;
    Prediction values;
    values.pHome = static_cast<int>(weightHome * 10000LL / total);
    values.pDraw = static_cast<int>(weightDraw * 10000LL / total);
    values.pAway = 10000 - values.pHome - values.pDraw;
    return values;
}

vector<Candidate> buildCandidates(const Prediction &values, const Match &match) {
    vector<Candidate> result;
    Candidate home;
    home.out = "H";
    home.prob = values.pHome;
    home.odds = match.hOdds;
    home.ev = home.prob * home.odds / 10000;
    result.push_back(home);
    Candidate draw;
    draw.out = "D";
    draw.prob = values.pDraw;
    draw.odds = match.dOdds;
    draw.ev = draw.prob * draw.odds / 10000;
    result.push_back(draw);
    Candidate away;
    away.out = "A";
    away.prob = values.pAway;
    away.odds = match.aOdds;
    away.ev = away.prob * away.odds / 10000;
    result.push_back(away);
    return result;
}

int orderOf(const string &outcome) {
    if (outcome == "H") {
        return 0;
    }
    if (outcome == "D") {
        return 1;
    }
    return 2;
}

vector<Candidate> rankCandidates(vector<Candidate> candidates) {
    sort(candidates.begin(), candidates.end(), [](const Candidate &left, const Candidate &right) {
        if (left.ev != right.ev) {
            return left.ev > right.ev;
        }
        if (left.prob != right.prob) {
            return left.prob > right.prob;
        }
        return orderOf(left.out) < orderOf(right.out);
    });
    return candidates;
}

bool bestCandidate(const vector<Candidate> &candidates, Candidate &best) {
    vector<Candidate> ordered = rankCandidates(candidates);
    if (ordered.empty()) {
        return false;
    }
    best = ordered.front();
    return true;
}
