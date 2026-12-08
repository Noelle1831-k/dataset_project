#ifndef COMMON_H
#define COMMON_H
#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define REG_MAX_GAMES 512
#define MAX_THEMES 4
#define THEME_LEN 17
#define ID_LEN 25
#define NAME_LEN 41
#define JOURNAL_LIMIT 512
#define MAX_ARGS 12
#define MAX_COMMAND_LEN 16
#define MAX_KEY_LEN 32
#define MAX_VALUE_LEN 128
#define MAX_LINE_LEN 4096

typedef enum { ST_OK = 0, ST_BAD_ARG, ST_NOT_FOUND, ST_EMPTY } StatusCode;

typedef struct {
    char code[24];
    char detail[96];
} Error;

typedef struct {
    char id[ID_LEN];
    char name[NAME_LEN];
    int min_players;
    int max_players;
    int minutes;
    int complexity;
    int rating;
    char themes[MAX_THEMES][THEME_LEN];
    int theme_count;
} Game;

typedef struct {
    int players;
    int minutes;
    int complexity;
    char themes[MAX_THEMES][THEME_LEN];
    int theme_count;
    int top;
} Preferences;

typedef struct {
    char key[MAX_KEY_LEN];
    char value[MAX_VALUE_LEN];
} Arg;

typedef struct {
    bool present;
    char command[MAX_COMMAND_LEN];
    Arg args[MAX_ARGS];
    int arg_count;
} LexLine;

typedef struct {
    Game games[REG_MAX_GAMES];
    size_t count;
} Registry;

typedef struct {
    Game *games;
    size_t count;
    bool has_pref;
    Preferences pref;
} Snapshot;

typedef struct {
    Snapshot entries[JOURNAL_LIMIT];
    size_t count;
} Journal;

typedef struct {
    Registry registry;
    Journal journal;
    bool has_pref;
    Preferences pref;
} OperationEngine;

typedef struct {
    Game game;
    int score;
} ScoredGame;

typedef struct {
    size_t total;
    size_t theme_count;
    int avg_min_players;
    int avg_max_players;
    int avg_minutes;
    int median_minutes;
    int avg_complexity_x100;
    int avg_rating_x100;
    int max_complexity;
} CatalogStats;

typedef struct {
    int changed;
    Game game;
} UpdateOutcome;

typedef struct {
    int64_t steps;
    size_t remaining;
    bool has_pref;
    Preferences pref;
} RollbackOutcome;

void err_set(Error *err, const char *code, const char *detail);
void lex_format_error(const Error *err, char *out, size_t cap);
bool lex_parse_line(const char *raw, LexLine *line, Error *err);
const char *lex_arg(const LexLine *line, const char *key);
bool lex_has(const LexLine *line, const char *key);
bool lex_ensure_allowed(const LexLine *line, const char *const *allowed, size_t count, Error *err);
bool lex_ensure_required(const LexLine *line, const char *const *required, size_t count, Error *err);
bool lex_decode_int(const LexLine *line, const char *key, bool required, int64_t fallback,
                    int64_t *out, Error *err);

bool dom_token(const char *raw, size_t limit, bool lower, char *out, size_t cap);
bool dom_parse_themes(const char *raw, char themes[MAX_THEMES][THEME_LEN], int *count, Error *err);
bool dom_validate_game(const Game *game, Error *err);
bool dom_build_game(const LexLine *line, Game *out, Error *err);
bool dom_apply_patch(const Game *game, const LexLine *line, Game *out, Error *err);
bool dom_build_preferences(const LexLine *line, Preferences *out, Error *err);

void reg_init(Registry *reg);
bool reg_contains(const Registry *reg, const char *id);
const Game *reg_find(const Registry *reg, const char *id);
bool reg_add(Registry *reg, const Game *game, Error *err);
bool reg_replace(Registry *reg, const Game *game, Error *err);
bool reg_remove(Registry *reg, const char *id, Game *out, Error *err);
size_t reg_export(const Registry *reg, Game *out);
void reg_restore(Registry *reg, const Game *games, size_t count);

void jrn_init(Journal *journal);
bool jrn_capture(Journal *journal, const Registry *reg, bool has_pref,
                 const Preferences *pref, Error *err);
bool jrn_rollback(Journal *journal, int64_t steps, Registry *reg, bool *has_pref,
                  Preferences *pref, size_t *remaining, Error *err);
void jrn_free(Journal *journal);

void ops_init(OperationEngine *engine);
bool ops_register(OperationEngine *engine, const LexLine *line, Game *out, Error *err);
bool ops_update(OperationEngine *engine, const LexLine *line, UpdateOutcome *out, Error *err);
bool ops_remove(OperationEngine *engine, const LexLine *line, Game *out, Error *err);
bool ops_set_preferences(OperationEngine *engine, const LexLine *line, Error *err);
bool ops_recommend_top(const OperationEngine *engine, const LexLine *line, int *top, Error *err);
bool ops_rollback(OperationEngine *engine, const LexLine *line, RollbackOutcome *out, Error *err);
void ops_free(OperationEngine *engine);

bool srch_eligible(const Game *game, const Preferences *pref);
int srch_theme_affinity(const Game *game, const Preferences *pref);
int srch_score(const Game *game, const Preferences *pref);
size_t srch_rank(const Game *games, size_t count, const Preferences *pref, int top,
                 ScoredGame *out);

void met_compute(const Game *games, size_t count, CatalogStats *stats);
void met_render_stats(const CatalogStats *stats, char *out, size_t cap);
void met_render_themes(const char themes[MAX_THEMES][THEME_LEN], int count, char *out, size_t cap);
void met_render_pref(const Preferences *pref, char *out, size_t cap);
void met_render_game(int rank, const Game *game, int score, char *out, size_t cap);
#endif
