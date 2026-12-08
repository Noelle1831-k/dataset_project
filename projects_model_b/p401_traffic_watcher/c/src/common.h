#ifndef TRAFFIC_WATCHER_COMMON_H
#define TRAFFIC_WATCHER_COMMON_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>
#include <errno.h>

#define SEG_ID_CAP 64
#define SEG_NAME_CAP 64
#define SEG_CAP 512
#define JOURNAL_CAP 1024
#define PARAM_CAP 16
#define KEY_CAP 16
#define VALUE_CAP 64
#define LINE_CAP 24
#define TEXT_CAP 256

typedef enum {
    ST_OK = 0,
    ST_BAD_ARG,
    ST_NOT_FOUND,
    ST_EMPTY,
    ST_DUP,
    ST_RANGE,
    ST_SYNTAX
} StatusCode;

const char *st_name(StatusCode code);

typedef struct {
    char key[KEY_CAP];
    char value[VALUE_CAP];
} Param;

typedef struct {
    bool blank;
    char verb[KEY_CAP];
    Param params[PARAM_CAP];
    size_t nparams;
} ParsedLine;

StatusCode lex_parse(const char *line, ParsedLine *out);
StatusCode lex_ensure(const ParsedLine *line, const char *const *allowed,
                      size_t count);
StatusCode lex_int(const ParsedLine *line, const char *key, int64_t fallback,
                   bool required, int64_t low, int64_t high, int64_t *out);
StatusCode lex_id(const ParsedLine *line, const char *key, char *out,
                  size_t capacity);
StatusCode lex_name(const ParsedLine *line, char *out, size_t capacity);
void lex_upper(const char *source, char *out, size_t capacity);

typedef struct {
    char id[SEG_ID_CAP];
    char name[SEG_NAME_CAP];
    int64_t speed;
    int64_t flow;
    int64_t occ;
    int64_t score;
    char status[16];
} Segment;

bool dom_status_valid(const char *value);
int64_t dom_score(int64_t speed, int64_t flow, int64_t occ);
const char *dom_classify(int64_t score);
StatusCode dom_build(const char *id, const char *name, int64_t speed,
                     int64_t flow, int64_t occ, Segment *out);
StatusCode dom_update(const Segment *base, int64_t speed, int64_t flow,
                      int64_t occ, Segment *out);

typedef struct {
    Segment items[SEG_CAP];
    size_t count;
} Registry;

StatusCode reg_add(Registry *reg, const Segment *segment);
const Segment *reg_get(const Registry *reg, const char *id);
StatusCode reg_remove(Registry *reg, const char *id, Segment *removed);
void reg_restore(Registry *reg, const Segment *segment);
size_t reg_count(const Registry *reg);
size_t reg_all(const Registry *reg, Segment *out, size_t capacity);
void reg_status_counts(const Registry *reg, int counts[4]);

typedef struct {
    char kind[16];
    Segment before;
} Change;

typedef struct {
    Change entries[JOURNAL_CAP];
    size_t count;
} Journal;

StatusCode jrn_record(Journal *journal, const char *kind, const Segment *before);
size_t jrn_depth(const Journal *journal);
StatusCode jrn_replay(Journal *journal, Registry *reg, int64_t steps,
                      size_t *applied, size_t *remaining);

typedef struct {
    char lines[LINE_CAP][TEXT_CAP];
    size_t count;
} LineBuf;

void lb_reset(LineBuf *out);
void lb_push(LineBuf *out, const char *text);
void met_action(LineBuf *out, const char *verb, const Segment *segment);
void met_segment(LineBuf *out, const Segment *segment);
void met_aggregate(LineBuf *out, const Segment *segments, size_t count,
                   const int counts[4], const char *top_id);
void met_filter_row(LineBuf *out, const Segment *segment);
void met_filter_header(LineBuf *out, size_t total);
void met_rank_row(LineBuf *out, size_t rank, const Segment *segment);
void met_board_header(LineBuf *out, size_t total);

StatusCode ops_register(Registry *reg, Journal *journal, const ParsedLine *line,
                        LineBuf *out);
StatusCode ops_update(Registry *reg, Journal *journal, const ParsedLine *line,
                      LineBuf *out);
StatusCode ops_remove(Registry *reg, Journal *journal, const ParsedLine *line,
                      LineBuf *out);
StatusCode ops_rollback(Registry *reg, Journal *journal, const ParsedLine *line,
                        LineBuf *out);

StatusCode srch_filter(const Registry *reg, const ParsedLine *line, LineBuf *out);
StatusCode srch_leaderboard(const Registry *reg, const ParsedLine *line,
                            LineBuf *out);
size_t srch_order(Segment *segments, size_t count);

#endif
