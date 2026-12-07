#include "app.h"

static void set_error(char *message, const char *text) {
    snprintf(message, 160, "%s", text);
}

bool apply_init(State *state, char tokens[][MAX_TOKEN], int count, char *message) {
    if (count != 2) {
        set_error(message, "ERR SYNTAX");
        return false;
    }
    if (state->initialized) {
        set_error(message, "ERR STATE");
        return false;
    }
    long long amount = 0;
    if (!positive_int(tokens[1], &amount)) {
        set_error(message, "ERR ARG");
        return false;
    }
    if (amount > 1000000000LL) {
        set_error(message, "ERR RANGE");
        return false;
    }
    state->initialized = true;
    state->initial_bankroll = amount;
    state->bankroll = amount;
    snprintf(message, 160, "OK INIT %lld", amount);
    return true;
}

bool apply_match(State *state, char tokens[][MAX_TOKEN], int count, char *message) {
    if (!state->initialized) {
        set_error(message, "ERR STATE");
        return false;
    }
    if (count != 9) {
        set_error(message, "ERR SYNTAX");
        return false;
    }
    if (!valid_id(tokens[1]) || !valid_team(tokens[2]) || !valid_team(tokens[3])) {
        set_error(message, "ERR ARG");
        return false;
    }
    int odds[3];
    int forms[2];
    for (int index = 0; index < 3; index += 1) {
        if (!parse_odds(tokens[4 + index], &odds[index])) {
            set_error(message, "ERR RANGE");
            return false;
        }
    }
    for (int index = 0; index < 2; index += 1) {
        if (!parse_form(tokens[7 + index], &forms[index])) {
            set_error(message, "ERR RANGE");
            return false;
        }
    }
    if (find_match(state, tokens[1]) != NULL) {
        set_error(message, "ERR DUP");
        return false;
    }
    Match match = make_match(tokens[1], tokens[2], tokens[3], odds[0], odds[1], odds[2],
                             forms[0], forms[1]);
    if (!append_match(state, &match)) {
        set_error(message, "ERR RANGE");
        return false;
    }
    snprintf(message, 160, "OK MATCH %s", tokens[1]);
    return true;
}

static int odds_for(const Match *match, char outcome) {
    if (outcome == 'H') {
        return match->h_odds;
    }
    if (outcome == 'D') {
        return match->d_odds;
    }
    return match->a_odds;
}

bool apply_bet(State *state, char tokens[][MAX_TOKEN], int count, char *message) {
    if (!state->initialized) {
        set_error(message, "ERR STATE");
        return false;
    }
    if (count != 5) {
        set_error(message, "ERR SYNTAX");
        return false;
    }
    char outcome = '-';
    long long stake = 0;
    if (!valid_id(tokens[1]) || !valid_id(tokens[2]) ||
        !parse_outcome(tokens[3], &outcome) || !positive_int(tokens[4], &stake)) {
        set_error(message, "ERR ARG");
        return false;
    }
    if (find_bet(state, tokens[1]) != NULL) {
        set_error(message, "ERR DUP");
        return false;
    }
    Match *match = find_match(state, tokens[2]);
    if (match == NULL) {
        set_error(message, "ERR NOTFOUND");
        return false;
    }
    if (match->result != '-') {
        set_error(message, "ERR SETTLED");
        return false;
    }
    if (stake > state->bankroll) {
        set_error(message, "ERR FUNDS");
        return false;
    }
    int odds = odds_for(match, outcome);
    Bet bet = make_bet(tokens[1], tokens[2], outcome, stake, odds);
    if (!append_bet(state, &bet)) {
        set_error(message, "ERR RANGE");
        return false;
    }
    state->bankroll -= stake;
    snprintf(message, 160, "OK BET %s %s %c %lld %d %lld", tokens[1], tokens[2], outcome,
             stake, odds, state->bankroll);
    return true;
}

bool apply_settle(State *state, char tokens[][MAX_TOKEN], int count, char *message) {
    if (!state->initialized) {
        set_error(message, "ERR STATE");
        return false;
    }
    if (count != 3) {
        set_error(message, "ERR SYNTAX");
        return false;
    }
    char result = '-';
    if (!valid_id(tokens[1]) || !parse_outcome(tokens[2], &result)) {
        set_error(message, "ERR ARG");
        return false;
    }
    Match *match = find_match(state, tokens[1]);
    if (match == NULL) {
        set_error(message, "ERR NOTFOUND");
        return false;
    }
    if (match->result != '-') {
        set_error(message, "ERR SETTLED");
        return false;
    }
    int settled = 0;
    int wins = 0;
    for (int index = 0; index < state->bet_count; index += 1) {
        Bet *bet = &state->bets[index];
        if (strcmp(bet->mid, tokens[1]) != 0 || bet->status != 0) {
            continue;
        }
        settled += 1;
        if (bet->outcome == result) {
            wins += 1;
            bet->status = 1;
            bet->payout = bet->stake * bet->odds / 100;
            state->bankroll += bet->payout;
        } else {
            bet->status = 2;
            bet->payout = 0;
        }
    }
    match->result = result;
    snprintf(message, 160, "OK SETTLE %s %c %d %d %lld", tokens[1], result, settled, wins,
             state->bankroll);
    return true;
}
