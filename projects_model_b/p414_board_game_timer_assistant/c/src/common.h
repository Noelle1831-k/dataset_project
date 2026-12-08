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

#define MAX_TIMERS 320
#define MAX_JOURNAL 4096
#define MAX_PAIRS 12
#define MAX_LINE 512

typedef enum {
    ST_OK = 0,
    ST_SYNTAX,
    ST_BAD_ARG,
    ST_NOT_FOUND,
    ST_EMPTY,
    ST_DUP,
    ST_STATE,
    ST_RANGE
} StatusCode;

typedef enum {
    TS_ACTIVE = 0,
    TS_PAUSED,
    TS_FINISHED
} TimerState;

typedef struct {
    char ident[17];
    char phase[13];
    int64_t turns;
    int64_t budget;
    int64_t alert;
    int64_t used;
    int64_t elapsed;
    int64_t alerts;
    bool flagged;
    TimerState state;
    int64_t total_turns;
} Timer;

typedef struct {
    char key[24];
    char value[64];
} Pair;

typedef struct {
    char cmd[24];
    Pair pairs[MAX_PAIRS];
    int npairs;
} ParsedLine;

typedef struct {
    StatusCode code;
    char detail[96];
} CliError;

typedef struct {
    Timer items[MAX_TIMERS];
    int count;
} Registry;

typedef struct {
    char op[8];
    char ident[17];
    bool present;
    Timer before;
} JournalEntry;

typedef struct {
    JournalEntry entries[MAX_JOURNAL];
    int count;
} Journal;

typedef struct {
    Registry registry;
    Journal journal;
    int64_t commands;
    int64_t ticks;
    int64_t rollbacks;
} Engine;

typedef struct {
    char *data;
    size_t len;
    size_t cap;
} OutBuf;

void err_set(CliError *err, StatusCode code, const char *fmt, ...);
const char *st_name(StatusCode code);

char *lex_trim(char *raw);
const char *lex_get(const ParsedLine *line, const char *key);
StatusCode lex_parse(char *line, ParsedLine *out, CliError *err);
StatusCode lex_check(const ParsedLine *line, const char *const *allowed,
                     int nallowed, const char *const *required,
                     int nrequired, CliError *err);
StatusCode lex_int(const ParsedLine *line, const char *key, int64_t low,
                   int64_t high, int64_t *out, CliError *err);
StatusCode lex_name(const ParsedLine *line, const char *key, size_t limit,
                    char *dest, size_t cap, CliError *err);

void dom_create(Timer *timer, const char *ident, const char *phase,
                int64_t turns, int64_t budget, int64_t alert);
int64_t dom_remaining(const Timer *timer);
const char *dom_state_name(TimerState state);
bool dom_hold(Timer *timer);
bool dom_resume(Timer *timer);
bool dom_end_turn(Timer *timer);
bool dom_consume(Timer *timer, int64_t seconds, int64_t *ended, bool *alerted);

void reg_init(Registry *registry);
bool reg_add(Registry *registry, const Timer *timer);
Timer *reg_get(Registry *registry, const char *ident);
void reg_restore(Registry *registry, const char *ident, bool present,
                 const Timer *before);
int reg_copy(const Registry *registry, Timer *out, int cap);
int reg_size(const Registry *registry);

void jrn_init(Journal *journal);
bool jrn_record(Journal *journal, const char *op, const char *ident,
                bool present, const Timer *before);
int jrn_size(const Journal *journal);
bool jrn_can_take(const Journal *journal, int count);
JournalEntry *jrn_back(Journal *journal, int offset);
void jrn_drop(Journal *journal, int count);

StatusCode ops_register(Engine *engine, const char *ident, const char *phase,
                        int64_t turns, int64_t budget, int64_t alert,
                        OutBuf *out, CliError *err);
StatusCode ops_tick(Engine *engine, const char *ident, int64_t seconds,
                    OutBuf *out, CliError *err);
StatusCode ops_hold(Engine *engine, const char *ident, OutBuf *out,
                    CliError *err);
StatusCode ops_resume(Engine *engine, const char *ident, OutBuf *out,
                      CliError *err);
StatusCode ops_next(Engine *engine, const char *ident, OutBuf *out,
                    CliError *err);
StatusCode ops_rollback(Engine *engine, int64_t count, OutBuf *out,
                        CliError *err);
StatusCode ops_filter(const Engine *engine, const char *phase,
                      const char *state, int band, OutBuf *out);
StatusCode ops_rank(const Engine *engine, int64_t limit, const char *phase,
                    OutBuf *out);
StatusCode ops_report(Engine *engine, const char *ident, OutBuf *out,
                      CliError *err);
StatusCode ops_stats(const Engine *engine, OutBuf *out);

int srch_match(const Timer *timer, const char *phase, const char *state,
               int band);
int srch_select(const Timer *items, int count, const char *phase,
                const char *state, int band, Timer *rows, int cap);
int srch_topk(const Timer *items, int count, int64_t limit, const char *phase,
              Timer *rows, int cap);

int64_t met_mean(const int64_t *values, int count);
int64_t met_median(const int64_t *values, int count);
int64_t met_percentile(const int64_t *values, int count, int64_t num,
                       int64_t den);
void met_filter(const Timer *rows, int count, OutBuf *out);
void met_rank(const Timer *rows, int count, OutBuf *out);
void met_stats(const Timer *items, int count, int64_t ticks, int64_t rollbacks,
               OutBuf *out);
void out_init(OutBuf *out, char *data, size_t cap);
void out_line(OutBuf *out, const char *fmt, ...);

#endif
