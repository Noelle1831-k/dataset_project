#ifndef ENGINE_COMMON_H
#define ENGINE_COMMON_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define MAX_ID_LEN 16
#define MAX_NAME_LEN 24
#define MAX_SEED INT64_C(1000000000)
#define MAX_UNDO 50
#define MAX_LIMIT 10
#define MAX_PARAMS 8
#define MAX_LINE 1024
#define MAX_OUT_LINES 14
#define MAX_OUT_TEXT 320

typedef enum { ST_OK = 0, ST_BAD_ARG, ST_NOT_FOUND, ST_EMPTY } StatusCode;
typedef enum { SORT_PTS = 0, SORT_GOALS, SORT_SHOTS, SORT_ACC } SortKey;
typedef enum { SIDE_HOME = 0, SIDE_AWAY = 1 } Side;
typedef enum { ACT_SHOT = 0, ACT_PASS, ACT_PRESS, ACT_FOUL } ActionKind;

typedef struct {
    int64_t goals;
    int64_t shots;
    int64_t ontarget;
    int64_t passes;
    int64_t completed;
    int64_t presses;
    int64_t turnovers;
    int64_t fouls;
    int64_t yellow;
    int64_t red;
} DomStats;

typedef struct {
    char mid[MAX_ID_LEN + 1];
    char home[MAX_NAME_LEN + 1];
    char away[MAX_NAME_LEN + 1];
    char venue[8];
    char weather[6];
    int64_t seed;
    int64_t tick;
    int64_t score[2];
    DomStats stats[2];
    int64_t events;
    int64_t undos;
} DomMatch;

typedef struct {
    int64_t tick;
    int64_t score[2];
    DomStats stats[2];
    int64_t events;
} DomSnapshot;

typedef struct {
    char command[16];
    char keys[MAX_PARAMS][24];
    char values[MAX_PARAMS][32];
    int count;
} Request;

typedef struct {
    char lines[MAX_OUT_LINES][MAX_OUT_TEXT];
    int count;
} OutBuf;

typedef struct {
    DomMatch **items;
    int count;
    int capacity;
    int64_t created;
    int64_t removed;
} Registry;

typedef struct {
    char mid[MAX_ID_LEN + 1];
    DomSnapshot *snaps;
    int count;
    int capacity;
} JournalTrack;

typedef struct {
    JournalTrack *tracks;
    int count;
    int capacity;
    int64_t checkpoints;
    int64_t undos;
} Journal;

typedef struct {
    Registry registry;
    Journal journal;
} Cli;

void out_add_line(OutBuf *out, const char *text);

// lexer.c
bool lex_is_name(const char *text);
bool lex_parse_id(const char *text, char *out, size_t cap);
bool lex_parse_int(const char *text, int64_t low, int64_t high, int64_t *out);
bool lex_parse(const char *line, Request *request);
const char *lex_get(const Request *request, const char *key);
bool lex_require(const Request *request, const char **keys, int count);
bool lex_only(const Request *request, const char **keys, int count);

// domain.c
int dom_side_index(const char *side);
int dom_kind_index(const char *kind);
const char *dom_side_name(int side);
bool dom_valid_venue(const char *venue);
bool dom_valid_weather(const char *weather);
void dom_match_init(DomMatch *match, const char *mid, const char *home,
                    const char *away, const char *venue, const char *weather,
                    int64_t seed);
DomSnapshot dom_snapshot(const DomMatch *match);
void dom_restore(DomMatch *match, const DomSnapshot *snapshot);

// registry.c
bool reg_init(Registry *registry);
void reg_free(Registry *registry);
bool reg_add(Registry *registry, const DomMatch *match);
DomMatch *reg_get(Registry *registry, const char *mid);
bool reg_contains(const Registry *registry, const char *mid);
bool reg_remove(Registry *registry, const char *mid);
int reg_size(const Registry *registry);
int reg_order(const Registry *registry, DomMatch **out, int capacity);

// journal.c
bool jrn_init(Journal *journal);
void jrn_free(Journal *journal);
bool jrn_push(Journal *journal, const char *mid, const DomSnapshot *snapshot);
int jrn_depth(const Journal *journal, const char *mid);
int jrn_rollback(Journal *journal, DomMatch *match, int count);
void jrn_drop(Journal *journal, const char *mid);

// ops.c
int64_t ops_roll(int64_t seed, int64_t tick, int side, int kind);
int64_t ops_shot_chance(const DomMatch *match, int side);
StatusCode ops_act(DomMatch *match, Journal *journal, int side, int kind,
                   char *result, size_t cap);
int ops_undo(DomMatch *match, Journal *journal, int count);

// search.c
typedef struct {
    int64_t pts;
    int64_t goals;
    int64_t shots;
    int64_t acc;
} SrchTotals;

SrchTotals srch_totals(const DomMatch *match);
bool srch_parse_sort(const char *text, SortKey *out);
int srch_rank(DomMatch **items, int count, SortKey key, int limit,
              DomMatch **out, int capacity);
void srch_leaderboard(DomMatch **items, int count, SortKey key, int limit,
                      OutBuf *out);

// metrics.c
int64_t met_accuracy(const DomStats *stats);
void met_cards(const DomStats *stats, char *out, size_t cap);
void met_state(const DomMatch *match, char *out, size_t cap);
void met_score(const DomMatch *match, char *out, size_t cap);
int64_t met_mean_goals(DomMatch **items, int count);
int64_t met_median_shots(DomMatch **items, int count);

// main.c
bool cli_init(Cli *cli);
void cli_free(Cli *cli);
void cli_run(Cli *cli);

#endif
