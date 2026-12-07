#ifndef P440_APP_H
#define P440_APP_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CHALLENGES 32
#define MAX_MISSIONS 64
#define MAX_PLAYS 128
#define MAX_HISTORY 2048
#define MAX_CLAIMS 64
#define ID_MAX 17
#define NAME_MAX 25
#define MODE_MAX 10
#define TOKEN_COUNT 12
#define TOKEN_LEN 1200
#define OUT_COUNT 260
#define OUT_LEN 1536
#define INPUT_LEN 4096

typedef enum {
    ERR_NONE = 0,
    ERR_BAD_ARGS,
    ERR_BAD_ID,
    ERR_DUP_ID,
    ERR_UNKNOWN_ID,
    ERR_RANGE,
    ERR_BAD_MODE,
    ERR_DUP_MISSION,
    ERR_DUP_PLAYER,
    ERR_UNKNOWN_MISSION,
    ERR_DUP_CLAIM,
    ERR_LATE_REQUIRED,
    ERR_BAD_FLAG,
    ERR_NO_UNDO,
    ERR_UNKNOWN_COMMAND,
    ERR_CAPACITY,
    ERR_INTERNAL
} ErrorCode;

typedef struct {
    int count;
    char items[TOKEN_COUNT][TOKEN_LEN];
} TokenList;

typedef struct {
    int count;
    char items[MAX_CLAIMS][ID_MAX];
} ClaimList;

typedef struct {
    char id[ID_MAX];
    int points;
    int cost;
    int required;
} Mission;

typedef struct {
    char pid[ID_MAX];
    int raw;
    int bonus;
    int total;
    int extra;
    int mission_cost;
    int spend;
    int valid;
    int claims[MAX_CLAIMS];
    int claim_count;
} Play;

typedef enum {
    ACT_CREATE = 0,
    ACT_MISSION,
    ACT_LIMIT,
    ACT_PLAY
} ActionKind;

typedef struct {
    ActionKind kind;
    char mid[ID_MAX];
    char pid[ID_MAX];
    int old_budget;
} Action;

typedef struct {
    char id[ID_MAX];
    char name[NAME_MAX];
    char mode[MODE_MAX];
    int minp;
    int maxp;
    int difficulty;
    int target;
    int budget;
    Mission missions[MAX_MISSIONS];
    int mission_count;
    char mission_order[MAX_MISSIONS][ID_MAX];
    Play plays[MAX_PLAYS];
    int play_count;
    char play_order[MAX_PLAYS][ID_MAX];
    Action history[MAX_HISTORY];
    int history_count;
} Challenge;

typedef struct {
    Challenge challenges[MAX_CHALLENGES];
    int count;
} State;

typedef struct {
    int count;
    char lines[OUT_COUNT][OUT_LEN];
} Output;

void output_clear(Output *out);
void output_add(Output *out, const char *line);
const char *error_name(ErrorCode code);
ErrorCode tokenize_line(const char *line, TokenList *tokens);
ErrorCode parse_int(const char *text, int low, int high, int *value);
ErrorCode parse_id(const char *text, char out[ID_MAX]);
ErrorCode parse_flag(const char *text, int *value);
ErrorCode parse_claims(const char *text, const Challenge *challenge, ClaimList *claims);
ErrorCode need_count(const TokenList *tokens, int count);

void init_state(State *state);
Challenge *find_challenge(State *state, const char *cid);
int find_mission_index(const Challenge *challenge, const char *mid);
int find_play_index(const Challenge *challenge, const char *pid);
int play_count(const Challenge *challenge);
ErrorCode add_challenge(State *state, const char *cid, Challenge **out);
ErrorCode add_mission(Challenge *challenge, const char *mid, int points,
    int cost, int required);
ErrorCode add_play(Challenge *challenge, const Play *play);
void remove_challenge(State *state, const char *cid);
void remove_mission(Challenge *challenge, const char *mid);
void remove_play(Challenge *challenge, const char *pid);

int history_available(const Challenge *challenge);
void record_action(Challenge *challenge, ActionKind kind, const char *mid,
    const char *pid, int old_budget);
const char *action_name(ActionKind kind);
ErrorCode undo_last(State *state, const char *cid, ActionKind *kind);

ErrorCode create_challenge(State *state, const TokenList *tokens, Output *out);
ErrorCode add_mission_cmd(State *state, const TokenList *tokens, Output *out);
ErrorCode set_limit(State *state, const TokenList *tokens, Output *out);
ErrorCode add_play_cmd(State *state, const TokenList *tokens, Output *out);

ErrorCode query_answer(Challenge *challenge, const char *view, Output *out);
ErrorCode rank_lines(Challenge *challenge, int limit, Output *out);
ErrorCode stats_lines(Challenge *challenge, Output *out);

#endif
