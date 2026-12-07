#include "app.h"

void copy_text(char *dest, const char *source) {
    size_t length = strlen(source);
    if (length >= TEXT_CAP) {
        length = TEXT_CAP - 1;
    }
    memcpy(dest, source, length);
    dest[length] = '\0';
}

State new_state(void) {
    State state;
    memset(&state, 0, sizeof(state));
    state.initialized = false;
    state.initial_bankroll = 0;
    state.bankroll = 0;
    return state;
}

Match make_match(const char *mid, const char *home, const char *away, int h_odds,
                 int d_odds, int a_odds, int h_form, int a_form) {
    Match match;
    memset(&match, 0, sizeof(match));
    copy_text(match.mid, mid);
    copy_text(match.home, home);
    copy_text(match.away, away);
    match.h_odds = h_odds;
    match.d_odds = d_odds;
    match.a_odds = a_odds;
    match.h_form = h_form;
    match.a_form = a_form;
    match.result = '-';
    return match;
}

Bet make_bet(const char *bid, const char *mid, char outcome, long long stake, int odds) {
    Bet bet;
    memset(&bet, 0, sizeof(bet));
    copy_text(bet.bid, bid);
    copy_text(bet.mid, mid);
    bet.outcome = outcome;
    bet.stake = stake;
    bet.odds = odds;
    bet.status = 0;
    bet.payout = 0;
    return bet;
}

bool append_match(State *state, const Match *match) {
    if (state->match_count >= MAX_MATCHES) {
        return false;
    }
    state->matches[state->match_count] = *match;
    state->match_count += 1;
    return true;
}

bool append_bet(State *state, const Bet *bet) {
    if (state->bet_count >= MAX_BETS) {
        return false;
    }
    state->bets[state->bet_count] = *bet;
    state->bet_count += 1;
    return true;
}
