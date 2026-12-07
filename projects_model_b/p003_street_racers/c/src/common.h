#ifndef STREET_RACERS_COMMON_H
#define STREET_RACERS_COMMON_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define SR_MAX_RACERS 32
#define SR_MAX_RESULTS 4096
#define SR_JOURNAL_LIMIT 64
#define SR_COMMAND_LEN 16
#define SR_KEY_LEN 24
#define SR_VALUE_LEN 33
#define SR_NAME_LEN 20
#define SR_MAX_ARGS 12

typedef enum {
    ST_OK = 0,
    ST_BAD_ARG,
    ST_NOT_FOUND,
    ST_EMPTY
} StatusCode;

typedef struct {
    char id[SR_NAME_LEN + 1];
    char crew[SR_NAME_LEN + 1];
    char klass[8];
    int speed;
    int handling;
    int nitro;
    int runs;
    int total;
    int best;
    int busts;
    int last_score;
    int version;
} Racer;

typedef struct {
    char rid[SR_NAME_LEN + 1];
    char klass[8];
    int score;
    int busted;
} RaceResult;

typedef struct {
    Racer racers[SR_MAX_RACERS];
    RaceResult results[SR_MAX_RESULTS];
    int max_racers;
    int count;
    int result_count;
} Registry;

typedef struct {
    Racer racers[SR_MAX_RACERS];
    int racer_count;
    int result_count;
} Snapshot;

typedef struct {
    char label[32];
    Snapshot state;
} JournalEntry;

typedef struct {
    JournalEntry entries[SR_JOURNAL_LIMIT];
    int count;
} Journal;

typedef struct {
    char key[SR_KEY_LEN];
    char value[SR_VALUE_LEN];
} LexArg;

typedef struct {
    char command[SR_COMMAND_LEN];
    LexArg args[SR_MAX_ARGS];
    int arg_count;
    char error[12];
} LexedLine;

void lex_line(char *raw, LexedLine *out);
const char *lex_arg(const LexedLine *line, const char *key);
bool lex_missing(const LexedLine *line, const char *const *required, int count);
bool lex_extra(const LexedLine *line, const char *const *allowed, int count);
bool lex_parse_int(const char *text, int low, int high, int *out);
bool lex_parse_name(const char *text, char *out);
int lex_choice(const char *text, const char *const *choices, int count);

void dom_make_racer(Racer *racer, const char *id, const char *crew,
                    const char *klass, int speed, int handling, int nitro);
int dom_clamp(int value);
int dom_stat_value(const Racer *racer, const char *stat);
void dom_set_stat(Racer *racer, const char *stat, int value);
bool dom_invariants(const Racer *racer);

void reg_init(Registry *registry, int max_racers);
void reg_reset(Registry *registry, int max_racers);
int reg_limit(const Registry *registry);
int reg_count(const Registry *registry);
bool reg_add(Registry *registry, const Racer *racer);
Racer *reg_find(Registry *registry, const char *id);
const Racer *reg_find_const(const Registry *registry, const char *id);
void reg_record(Registry *registry, const Racer *racer, int score, int busted);
void reg_snapshot(const Registry *registry, Snapshot *out);
void reg_restore(Registry *registry, const Snapshot *state);

void jrn_clear(Journal *journal);
void jrn_record(Journal *journal, const char *label, const Registry *registry);
bool jrn_undo(Journal *journal, Registry *registry, char *label, size_t cap);

int ops_route_score(const Racer *racer, const char *route, int traffic, int heat);
int ops_busted(const Racer *racer, const char *route, int traffic, int heat);
StatusCode ops_register(Registry *registry, Journal *journal,
                        const LexedLine *line, char *out, size_t cap);
StatusCode ops_tune(Registry *registry, Journal *journal,
                    const LexedLine *line, char *out, size_t cap);
StatusCode ops_run(Registry *registry, Journal *journal,
                   const LexedLine *line, char *out, size_t cap);
StatusCode ops_undo(Registry *registry, Journal *journal,
                    const LexedLine *line, char *out, size_t cap);

void srch_standings(const Registry *registry, const LexedLine *line,
                    char *out, size_t cap);
void met_stats(const Registry *registry, const LexedLine *line,
               char *out, size_t cap);

#endif
