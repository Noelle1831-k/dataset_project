#ifndef APP_H
#define APP_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdarg.h>

#define MAX_TEAMS 256
#define MAX_FIXTURES 512
#define MAX_HISTORY 4096
#define MAX_TOKENS 16
#define ID_LEN 17
#define OUT_CAP 65536

enum {
    KIND_TEAM_NEW = 0,
    KIND_TEAM_UPDATE = 1,
    KIND_FIXTURE = 2,
    KIND_PREDICT = 3,
    KIND_EVAL = 4
};

typedef struct {
    char tid[ID_LEN];
    char sport[ID_LEN];
    long long w;
    long long d;
    long long l;
    long long gf;
    long long ga;
} Team;

typedef struct {
    char fid[ID_LEN];
    char home[ID_LEN];
    char away[ID_LEN];
    char sport[ID_LEN];
    long long seq;
    bool has_pred;
    long long ph;
    long long pd;
    long long pa;
    char pick[8];
    bool evaluated;
    char actual[8];
    long long skill;
} Fixture;

typedef struct {
    Team teams[MAX_TEAMS];
    int team_count;
    Fixture fixtures[MAX_FIXTURES];
    int fixture_count;
    long long seq;
} Store;

typedef struct {
    int kind;
    char key[ID_LEN];
    Team payload;
    bool has_payload;
} HistoryEntry;

typedef struct {
    long long seq;
    int kind;
    char key[ID_LEN];
} Action;

typedef struct {
    HistoryEntry entries[MAX_HISTORY];
    int depth;
    Action log[MAX_HISTORY];
    int log_count;
    long long counter;
} History;

int tokenize_line(char *line, char **tokens, int max_tokens);
bool is_id(const char *tok);
bool parse_int(const char *tok, long long *out);
bool parse_nonneg(const char *tok, long long *out);
bool arg_count(int ntokens, int want);
bool parse_status(const char *tok, char *out, size_t cap);

void store_init(Store *store);
Team make_team(const char *sport, long long wins, long long draws, long long losses, long long gf, long long ga);
Fixture make_fixture(const char *fid, const char *home, const char *away, const char *sport, long long seq);
int find_team(const Store *store, const char *tid);
int find_fixture(const Store *store, const char *fid);
bool team_exists(const Store *store, const char *tid);
bool fixture_exists(const Store *store, const char *fid);
Team snapshot_team(const Store *store, const char *tid);
void remove_team(Store *store, const char *tid);
void remove_fixture(Store *store, const char *fid);
void clear_prediction(Store *store, const char *fid);
void clear_evaluation(Store *store, const char *fid);
int fixture_order(const Store *store, int *out);

void history_init(History *hist);
void record_action(History *hist, int kind, const char *key, const Team *payload);
bool undo_action(History *hist, Store *store, char *label, char *key, size_t cap);
int recent_actions(const History *hist, long long limit, Action *out, int max_out);
const char *label_for_kind(int kind);

long long max3(long long a, long long b, long long c);
long long form_points(const Store *store, const char *tid);
long long team_power(const Store *store, const char *tid, bool at_home);
void distribution(const Store *store, const char *fid, long long *p_home, long long *p_draw, long long *p_away);
const char *pick_outcome(long long p_home, long long p_draw, long long p_away);
long long skill_score(long long p_home, long long p_draw, long long p_away, const char *actual);
void stats_report(const Store *store, char *out, size_t cap);

void cmd_team(char **tokens, int ntokens, Store *store, History *hist, char *out, size_t cap);
void cmd_fixture(char **tokens, int ntokens, Store *store, History *hist, char *out, size_t cap);
void cmd_predict(char **tokens, int ntokens, Store *store, History *hist, char *out, size_t cap);
void cmd_eval(char **tokens, int ntokens, Store *store, History *hist, char *out, size_t cap);
void cmd_query(char **tokens, int ntokens, Store *store, History *hist, char *out, size_t cap);
void cmd_rank(char **tokens, int ntokens, Store *store, History *hist, char *out, size_t cap);
void dispatch(char **tokens, int ntokens, Store *store, History *hist, char *out, size_t cap);
void append_line(char *out, size_t cap, const char *fmt, ...);

#endif
