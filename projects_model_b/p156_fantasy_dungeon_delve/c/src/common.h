#ifndef DUNGEON_COMMON_H
#define DUNGEON_COMMON_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>
#include <stdarg.h>

#define MIN_DEPTH 1
#define MAX_DEPTH 12
#define MAX_GOLD 1000
#define MAX_POWER 1000
#define MAX_THREAT 100
#define MAX_REWARD 100
#define ID_MAX_LEN 16
#define JOURNAL_LIMIT 32
#define BALANCE_LOW 3500
#define BALANCE_HIGH 6500
#define ALERT_THREAT 60

#define MAX_ENTITIES 64
#define MAX_TOKENS 16
#define MAX_ROOMS 12
#define NAME_CAP 24
#define OP_CAP 8
#define LINE_CAP 512
#define OUT_CAP 16384
#define SRC_CAP 4096

typedef enum { ST_OK = 0, ST_BAD_ARG, ST_NOT_FOUND, ST_EMPTY } StatusCode;

typedef enum { KIND_NONE = 0, KIND_TRAP, KIND_PUZZLE, KIND_MONSTER } Kind;

typedef struct {
    bool filled;
    Kind kind;
    int64_t threat;
    int64_t reward;
} Room;

typedef struct {
    Room rooms[MAX_ROOMS];
    int depth;
    int64_t gold;
    int64_t runs;
    int64_t last_score;
    int64_t total_cleared;
    char ident[NAME_CAP];
    char last_outcome[OP_CAP];
} Dungeon;

typedef struct {
    int64_t seq;
    char op[OP_CAP];
    Dungeon snap;
} JournalEntry;

typedef struct {
    Dungeon items[MAX_ENTITIES];
    int count;
} Registry;

typedef struct {
    JournalEntry *slots;
    int counts[MAX_ENTITIES];
    int64_t counter;
} Journal;

typedef struct {
    Registry reg;
    Journal jrn;
} Engine;

typedef struct {
    char *items[MAX_TOKENS];
    int count;
} TokenList;

typedef struct {
    char text[OUT_CAP];
    size_t len;
    bool overflow;
} OutBuf;

typedef struct {
    int slot;
    const Room *room;
} RoomRef;

typedef struct {
    int64_t depth;
    int64_t filled;
    int64_t threat_sum;
    int64_t reward_sum;
    int64_t threat_avg;
    int64_t reward_avg;
} Rollup;

void ob_init(OutBuf *out);
void ob_line(OutBuf *out, const char *fmt, ...);

int lex_split(char *line, TokenList *out);
void lex_upper_copy(const char *src, char *dst, size_t cap);
bool lex_parse_int(const char *token, int64_t *out);
bool lex_in_range(int64_t value, int64_t low, int64_t high);
bool lex_valid_id(const char *token);

bool dom_is_kind(const char *upper_token);
Kind dom_kind_of(const char *upper_token);
const char *dom_kind_name(Kind kind);
int64_t dom_effective_threat(const Room *room);
void dom_dungeon_init(Dungeon *dungeon, const char *ident, int depth, int64_t gold);
int64_t dom_filled_count(const Dungeon *dungeon);

void reg_init(Registry *reg);
int reg_find(const Registry *reg, const char *ident);
int reg_add(Registry *reg, const char *ident, int depth, int64_t gold);
int64_t reg_count(const Registry *reg);
int64_t reg_sum_runs(const Registry *reg);
int64_t reg_sum_cleared(const Registry *reg);
int reg_leader(const Registry *reg);
int reg_scored(const Registry *reg, int *out, int cap);

void jrn_init(Journal *jrn);
void jrn_free(Journal *jrn);
void jrn_record(Journal *jrn, int idx, const char *op, const Dungeon *snap);
bool jrn_pop(Journal *jrn, int idx, JournalEntry *out);
int jrn_size(const Journal *jrn, int idx);
const JournalEntry *jrn_at(const Journal *jrn, int idx, int pos);

int srch_room_scan(const Dungeon *dungeon, RoomRef *out, int cap);
int srch_filled(const Dungeon *dungeon, RoomRef *out, int cap);
bool srch_meets(const Room *room, int64_t min_threat, int64_t max_reward);
int srch_filter(const Dungeon *dungeon, int64_t min_threat, int64_t max_reward,
                RoomRef *out, int cap);
int srch_top(const Dungeon *dungeon, int64_t limit, RoomRef *out, int cap);

void met_rollup(const Dungeon *dungeon, Rollup *info);
int64_t met_balance_bp(int64_t threat_sum, int64_t reward_sum);
int64_t met_risky(const Dungeon *dungeon, int64_t threshold);
int64_t met_mean(const int64_t *values, int count);
int64_t met_median(int64_t *values, int count);
void met_fmt_state(const Dungeon *dungeon, char *buf, size_t cap);
void met_fmt_stats(int64_t dungeons, int64_t runs, int64_t cleared, const char *best,
                   int64_t best_score, int64_t mean, int64_t median, char *buf,
                   size_t cap);

void ops_boot(Engine *engine);
void ops_shutdown(Engine *engine);
void ops_do_init(Engine *engine, const TokenList *tokens, OutBuf *out);
void ops_do_place(Engine *engine, const TokenList *tokens, OutBuf *out);
void ops_do_delve(Engine *engine, const TokenList *tokens, OutBuf *out);
void ops_do_undo(Engine *engine, const TokenList *tokens, OutBuf *out);
void ops_do_eval(Engine *engine, const TokenList *tokens, OutBuf *out);
void ops_do_query(Engine *engine, const TokenList *tokens, OutBuf *out);
void ops_do_stats(Engine *engine, const TokenList *tokens, OutBuf *out);

#endif
