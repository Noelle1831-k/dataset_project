#ifndef BATTLE_COMMON_H
#define BATTLE_COMMON_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define MAX_ZONES 8
#define MAX_UNITS 32
#define MAX_TOKEN_LEN 24
#define MAX_TOKENS 8
#define MAX_FIELDS 8
#define OUT_LINE_MAX 160
#define OUT_MAX 40
#define JOURNAL_CAPACITY 64

#define STR_MIN 1
#define STR_MAX 999
#define MORALE_MAX 100
#define MOVE_MORALE_FLOOR 20
#define ADVANCE_LOW_STR 25
#define COUNTER_DIVISOR 4

typedef enum {
    ST_OK = 0,
    ST_BAD_ARG,
    ST_NOT_FOUND,
    ST_EMPTY
} StatusCode;

typedef enum {
    ERR_NONE = 0,
    ERR_SYNTAX,
    ERR_TYPE,
    ERR_ARG,
    ERR_RANGE,
    ERR_NOT_FOUND,
    ERR_EXISTS,
    ERR_STATE,
    ERR_SIDE,
    ERR_MORALE,
    ERR_LIMIT,
    ERR_EMPTY
} ErrorCode;

typedef enum {
    SIDE_BLUE = 0,
    SIDE_RED = 1
} SideId;

typedef enum {
    CLS_INF = 0,
    CLS_CAV = 1,
    CLS_ART = 2
} ClassId;

typedef enum {
    CMD_NONE = 0,
    CMD_INIT,
    CMD_DEPLOY,
    CMD_MOVE,
    CMD_STRIKE,
    CMD_ADVANCE,
    CMD_UNDO,
    CMD_REPORT,
    CMD_EXIT
} CommandId;

typedef struct {
    char uid[8];
    int seq;
    int side;
    int cls;
    int64_t strength;
    int64_t morale;
    int zone;
    bool active;
} Unit;

typedef struct {
    Unit units[MAX_UNITS];
    int count;
    int zones;
    int next_seq;
    int64_t tick;
} Board;

typedef struct {
    char key[16];
    char value[MAX_TOKEN_LEN + 1];
} Field;

typedef struct {
    Field items[MAX_FIELDS];
    int count;
} FieldList;

typedef struct {
    Board slots[JOURNAL_CAPACITY];
    int start;
    int count;
} Journal;

typedef struct {
    Board *board;
    Journal *journal;
} OpsContext;

typedef struct {
    char items[OUT_MAX][OUT_LINE_MAX];
    int count;
} LineBuf;

extern const char *const DOM_SIDES[];
extern const char *const DOM_CLASSES[];

const char *err_name(ErrorCode code);
int64_t dom_clamp(int64_t value, int64_t low, int64_t high);
int dom_side_from_text(const char *text, ErrorCode *err);
int dom_class_from_text(const char *text, ErrorCode *err);
const char *dom_side_name(int side);
const char *dom_class_name(int cls);
int64_t dom_matchup(int attacker_cls, int defender_cls);
ErrorCode dom_build_unit(int seq, const FieldList *fields, Unit *out);
void dom_render_unit(const Unit *unit, char *buf, size_t cap);

int lex_split(const char *line, char tokens[][MAX_TOKEN_LEN + 1], int max_tokens);
bool lex_is_int(const char *text);
int64_t lex_int(const char *text, int64_t low, int64_t high, ErrorCode *err);
int lex_enum_index(const char *text, const char *const *allowed, int count, ErrorCode *err);
const char *lex_field(const FieldList *fields, const char *key);
ErrorCode lex_fields(char tokens[][MAX_TOKEN_LEN + 1], int count,
                     const char *const *allowed, int allowed_count, FieldList *out);

void reg_reset(Board *board, int zones);
bool reg_initialized(const Board *board);
Unit *reg_find(Board *board, const char *uid);
ErrorCode reg_require(Board *board, const char *uid, Unit **out);
int reg_active_count(const Board *board);
int64_t reg_total_str(const Board *board, int side);
int64_t reg_total_morale(const Board *board, int side);
int reg_zone_count(const Board *board, int zone);
bool reg_append(Board *board, const Unit *unit);
void reg_snapshot(const Board *board, Board *out);
void reg_restore(Board *board, const Board *snap);

void jrn_clear(Journal *journal);
void jrn_record(Journal *journal, const Board *board);
StatusCode jrn_pop(Journal *journal, Board *out);
int jrn_depth(const Journal *journal);

ErrorCode ops_init(OpsContext *ctx, const FieldList *fields, LineBuf *out);
ErrorCode ops_deploy(OpsContext *ctx, const FieldList *fields, LineBuf *out);
ErrorCode ops_move(OpsContext *ctx, const FieldList *fields, LineBuf *out);
ErrorCode ops_strike(OpsContext *ctx, const FieldList *fields, LineBuf *out);
ErrorCode ops_advance(OpsContext *ctx, const FieldList *fields, LineBuf *out);
ErrorCode ops_undo(OpsContext *ctx, const FieldList *fields, LineBuf *out);

int srch_filter(const Board *board, int side, int zone, const char *uid,
                Unit *rows, int max_rows);
void srch_sort(Unit *rows, int count);
int srch_topk(Unit *rows, int count, int limit);
int srch_strongest(const Unit *rows, int count);

void out_push(LineBuf *buf, const char *fmt, ...);
int64_t met_mean(const int64_t *values, int count);
int64_t met_lower_median(const int64_t *values, int count);
int met_ready_count(const Unit *rows, int count);
void met_digest(const Board *board, LineBuf *out);
void met_render_units(const Unit *rows, int count, LineBuf *out);

#endif /* BATTLE_COMMON_H */
