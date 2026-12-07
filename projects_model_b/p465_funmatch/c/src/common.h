#ifndef FUNMATCH_COMMON_H
#define FUNMATCH_COMMON_H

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

#define MAX_PLAYERS 128
#define MAX_NAME 24
#define MAX_THEME 16
#define MAX_DIFFICULTY 16
#define MAX_FIELDS 7
#define MAX_LINE 1024
#define RESULT_CAP 8192

typedef enum {
    ST_OK = 0,
    ST_BAD_ARG,
    ST_BAD_NAME,
    ST_BAD_THEME,
    ST_BAD_DIFFICULTY,
    ST_NOT_FOUND,
    ST_DUPLICATE,
    ST_MOVES,
    ST_MATCHES,
    ST_TIME,
    ST_EMPTY,
    ST_RANGE,
    ST_TOP,
    ST_SYNTAX
} StatusCode;

typedef struct {
    char key[16];
    char value[128];
} Field;

typedef struct {
    char command[32];
    Field fields[MAX_FIELDS];
    int field_count;
} ParsedLine;

typedef struct {
    char name[MAX_NAME + 1];
    char theme[MAX_THEME];
    char difficulty[MAX_DIFFICULTY];
    int64_t best_score;
    int64_t last_score;
    int64_t games;
    int64_t completed_games;
    int64_t total_moves;
    int64_t total_matches;
    int64_t total_time_ms;
} Player;

typedef struct {
    Player players[MAX_PLAYERS];
    int count;
} Registry;

typedef struct {
    char operation[16];
    Registry *snapshot;
} JournalEntry;

typedef struct {
    JournalEntry *entries;
    size_t count;
    size_t capacity;
} Journal;

typedef struct {
    bool ok;
    StatusCode status;
    char text[RESULT_CAP];
} Result;

typedef struct {
    int64_t count;
    int64_t avg;
    int64_t median;
    int64_t p90;
    int64_t outliers;
} MetStats;

void text_trim(const char *source, char *dest, size_t cap);
void text_lower(const char *source, char *dest, size_t cap);
void text_upper(const char *source, char *dest, size_t cap);
StatusCode lex_tokenize(const char *line, ParsedLine *out);
Field *lex_field(ParsedLine *line, const char *key);
StatusCode lex_parse_uint(const char *text, int64_t *value);
StatusCode lex_allow_only(const ParsedLine *line, const char *const *names, int count);
const char *status_name(StatusCode status);
void result_ok(Result *result, const char *text);
void result_error(Result *result, StatusCode status);

StatusCode dom_name(const char *raw, char *out);
StatusCode dom_theme(const char *raw, char *out);
StatusCode dom_difficulty(const char *raw, char *out);
Player dom_make_player(const char *name, const char *theme, const char *difficulty);
int64_t dom_target_pairs(const char *difficulty);
int64_t dom_multiplier(const char *difficulty);
int64_t dom_score(int64_t moves, int64_t matches, int64_t time_ms,
                  const char *difficulty);
StatusCode dom_validate_game(const Player *player, int64_t moves,
                             int64_t matches, int64_t time_ms);

void reg_init(Registry *registry);
bool reg_add(Registry *registry, const Player *player);
Player *reg_find(Registry *registry, const char *name);
const Player *reg_find_const(const Registry *registry, const char *name);
bool reg_remove(Registry *registry, const char *name);
int reg_count(const Registry *registry);

void jrn_init(Journal *journal);
void jrn_free(Journal *journal);
bool jrn_record(Journal *journal, const Registry *registry, const char *operation);
size_t jrn_size(const Journal *journal);
int64_t jrn_rollback(Journal *journal, Registry *registry, int64_t steps,
                     StatusCode *status);
void jrn_handle(Journal *journal, Registry *registry, ParsedLine *line,
                Result *result);

void ops_register(Registry *registry, Journal *journal, ParsedLine *line,
                  Result *result);
void ops_update(Registry *registry, Journal *journal, ParsedLine *line,
                Result *result);
void ops_remove(Registry *registry, Journal *journal, ParsedLine *line,
                Result *result);
void ops_play(Registry *registry, Journal *journal, ParsedLine *line,
              Result *result);

bool srch_matches(const Player *player, const char *theme,
                  const char *difficulty, int64_t min_score);
void srch_handle_filter(Registry *registry, ParsedLine *line, Result *result);
void srch_handle_leaderboard(Registry *registry, ParsedLine *line,
                             Result *result);

void met_stats(const Player *players, int count, MetStats *stats);
void met_render_filter(const Player *players, int count, char *buffer,
                       size_t cap);
void met_render_leaderboard(const Player *players, int count, char *buffer,
                            size_t cap);

#endif
