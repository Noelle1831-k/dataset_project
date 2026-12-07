#include "app.h"

Prediction prediction(const Match *match) {
    long long raw_home = 100000000LL / match->h_odds;
    long long raw_draw = 100000000LL / match->d_odds;
    long long raw_away = 100000000LL / match->a_odds;
    long long weight_home = raw_home * 2 + match->h_form * 100LL;
    long long weight_draw = raw_draw * 3;
    long long weight_away = raw_away * 2 + match->a_form * 100LL;
    long long total = weight_home + weight_draw + weight_away;
    Prediction values;
    values.p_home = (int)(weight_home * 10000LL / total);
    values.p_draw = (int)(weight_draw * 10000LL / total);
    values.p_away = 10000 - values.p_home - values.p_draw;
    return values;
}

void build_candidates(const Prediction *values, const Match *match, Candidate out[3]) {
    out[0].out = 'H';
    out[0].prob = values->p_home;
    out[0].odds = match->h_odds;
    out[0].ev = out[0].prob * out[0].odds / 10000;
    out[1].out = 'D';
    out[1].prob = values->p_draw;
    out[1].odds = match->d_odds;
    out[1].ev = out[1].prob * out[1].odds / 10000;
    out[2].out = 'A';
    out[2].prob = values->p_away;
    out[2].odds = match->a_odds;
    out[2].ev = out[2].prob * out[2].odds / 10000;
}

static int order_of(char outcome) {
    if (outcome == 'H') {
        return 0;
    }
    if (outcome == 'D') {
        return 1;
    }
    return 2;
}

static bool better(const Candidate *left, const Candidate *right) {
    if (left->ev != right->ev) {
        return left->ev > right->ev;
    }
    if (left->prob != right->prob) {
        return left->prob > right->prob;
    }
    return order_of(left->out) < order_of(right->out);
}

void rank_candidates(Candidate items[3]) {
    for (int index = 1; index < 3; index += 1) {
        Candidate current = items[index];
        int position = index;
        while (position > 0 && better(&current, &items[position - 1])) {
            items[position] = items[position - 1];
            position -= 1;
        }
        items[position] = current;
    }
}

bool best_candidate(const Candidate items[3], Candidate *best) {
    Candidate ordered[3];
    for (int index = 0; index < 3; index += 1) {
        ordered[index] = items[index];
    }
    rank_candidates(ordered);
    *best = ordered[0];
    return true;
}
