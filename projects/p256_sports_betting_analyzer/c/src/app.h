#ifndef APP_H
#define APP_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_MATCHES 256
#define MAX_BETS 1024
#define MAX_HISTORY 64
#define MAX_TOKEN 32
#define MAX_TOKENS 16
#define TEXT_CAP 25

typedef struct {
    char mid[TEXT_CAP];
    char home[TEXT_CAP];
    char away[TEXT_CAP];
    int h_odds;
    int d_odds;
    int a_odds;
    int h_form;
    int a_form;
    char result;
} Match;

typedef struct {
    char bid[TEXT_CAP];
    char mid[TEXT_CAP];
    char outcome;
    long long stake;
    int odds;
    int status;
    long long payout;
} Bet;

typedef struct {
    bool initialized;
    long long initial_bankroll;
    long long bankroll;
    Match matches[MAX_MATCHES];
    int match_count;
    Bet bets[MAX_BETS];
    int bet_count;
} State;

typedef struct {
    char label[8];
    State state;
} Snapshot;

typedef struct {
    Snapshot entries[MAX_HISTORY];
    int count;
} History;

typedef struct {
    int pending;
    int won;
    int lost;
} Counts;

typedef struct {
    int p_home;
    int p_draw;
    int p_away;
} Prediction;

typedef struct {
    char out;
    int prob;
    int odds;
    int ev;
} Candidate;

int split_line(char *line, char tokens[][MAX_TOKEN], int max_tokens);
bool parse_int_token(const char *token, long long *value);
bool positive_int(const char *token, long long *value);
bool nonnegative_int(const char *token, long long *value);
bool valid_id(const char *token);
bool valid_team(const char *token);
bool parse_outcome(const char *token, char *value);
bool parse_odds(const char *token, int *value);
bool parse_form(const char *token, int *value);

void copy_text(char *dest, const char *source);
State new_state(void);
Match make_match(const char *mid, const char *home, const char *away, int h_odds,
                 int d_odds, int a_odds, int h_form, int a_form);
Bet make_bet(const char *bid, const char *mid, char outcome, long long stake, int odds);
bool append_match(State *state, const Match *match);
bool append_bet(State *state, const Bet *bet);

void history_init(History *history);
bool history_push(History *history, const char *label, const State *snapshot);
bool history_pop(History *history, char *label, State *snapshot);
int history_depth(const History *history);

bool apply_init(State *state, char tokens[][MAX_TOKEN], int count, char *message);
bool apply_match(State *state, char tokens[][MAX_TOKEN], int count, char *message);
bool apply_bet(State *state, char tokens[][MAX_TOKEN], int count, char *message);
bool apply_settle(State *state, char tokens[][MAX_TOKEN], int count, char *message);

Match *find_match(State *state, const char *mid);
Bet *find_bet(State *state, const char *bid);
Counts status_counts(const State *state);
long long open_stake(const State *state);
int settled_count(const State *state);
bool is_settled(const Bet *bet);

Prediction prediction(const Match *match);
void build_candidates(const Prediction *values, const Match *match, Candidate out[3]);
void rank_candidates(Candidate items[3]);
bool best_candidate(const Candidate items[3], Candidate *best);

long long trunc_div(long long numerator, long long denominator);
void summarize(const State *state, char *output, size_t capacity);

#endif
