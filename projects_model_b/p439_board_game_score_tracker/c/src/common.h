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

#define MAX_TOKENS 10
#define TOKEN_LEN 64
#define NAME_MAX_LEN 16
#define GAME_MAX_LEN 12
#define JOURNAL_LIMIT 4096
#define OUT_CAP 262144

typedef enum {
    ST_OK = 0,
    ST_BAD_ARG,
    ST_RANGE,
    ST_DUP,
    ST_NOT_FOUND,
    ST_SYNTAX,
    ST_EMPTY
} StatusCode;

typedef struct {
    StatusCode code;
    const char *field;
    char value[64];
} OpError;

typedef struct {
    int64_t pid;
    char name[NAME_MAX_LEN + 1];
    char game[GAME_MAX_LEN + 1];
    int64_t score;
    int64_t plays;
    bool alive;
} Player;

typedef struct {
    Player *slots;
    size_t used;
    size_t cap;
    int64_t live;
    int64_t registered;
    int64_t removed;
    int64_t updates;
    int64_t rollbacks;
} Registry;

typedef struct {
    int kind;
    int64_t pid;
    int64_t score;
    int64_t plays;
    char name[NAME_MAX_LEN + 1];
    char game[GAME_MAX_LEN + 1];
} JournalEntry;

enum { JRN_REGISTER = 0, JRN_UPDATE = 1, JRN_REMOVE = 2 };

typedef struct {
    JournalEntry *entries;
    size_t count;
    size_t limit;
} Journal;

typedef struct {
    Registry *reg;
    Journal *jrn;
} Engine;

typedef struct {
    char tokens[MAX_TOKENS][TOKEN_LEN];
    int count;
} TokenList;

typedef struct {
    char data[OUT_CAP];
    size_t len;
} OutBuf;

/* lexer.c */
int lex_split(const char *line, TokenList *out);
void lex_upcase(char *text);
bool lex_arity(const TokenList *tokens, int low, int high, OpError *err);
bool lex_is_ident(const char *text, size_t max_len);
bool lex_decode_int(const char *text, int64_t low, int64_t high, const char *field,
                    int64_t *out, OpError *err);
bool lex_decode_id(const char *text, int64_t *out, OpError *err);
bool lex_decode_delta(const char *text, int64_t *out, OpError *err);
bool lex_decode_limit(const char *text, int64_t low, int64_t high, const char *field,
                      int64_t *out, OpError *err);
bool lex_decode_name(const char *text, char *out, OpError *err);
bool lex_decode_game(const char *text, char *out, OpError *err);

/* domain.c */
Player dom_make_player(int64_t pid, const char *name, const char *game);
int64_t dom_clamp_score(int64_t value);
void dom_apply_delta(Player *player, int64_t delta, int64_t *clamped, int64_t *alert);
bool dom_valid(const Player *player);

/* registry.c */
bool reg_init(Registry *reg);
void reg_free(Registry *reg);
bool reg_add(Registry *reg, const Player *player);
Player *reg_find(Registry *reg, int64_t pid);
bool reg_remove(Registry *reg, int64_t pid, Player *out);
bool reg_restore(Registry *reg, const JournalEntry *entry);
size_t reg_collect(Registry *reg, const char *game, Player *buf, size_t cap);
int64_t reg_total(const Registry *reg);
bool reg_has_game(const Registry *reg, const char *game);

/* journal.c */
bool jrn_init(Journal *jrn, size_t limit);
void jrn_free(Journal *jrn);
void jrn_record_register(Journal *jrn, int64_t pid);
void jrn_record_update(Journal *jrn, const Player *player);
void jrn_record_remove(Journal *jrn, const Player *player);
size_t jrn_depth(const Journal *jrn);
int64_t jrn_revert(Journal *jrn, int64_t count, Registry *reg);

/* ops.c */
StatusCode ops_register(Engine *eng, const TokenList *tokens, OutBuf *out, OpError *err);
StatusCode ops_update(Engine *eng, const TokenList *tokens, OutBuf *out, OpError *err);
StatusCode ops_remove(Engine *eng, const TokenList *tokens, OutBuf *out, OpError *err);
StatusCode ops_rollback(Engine *eng, const TokenList *tokens, OutBuf *out, OpError *err);

/* search.c */
int srch_compare(const Player *left, const Player *right);
StatusCode srch_filter(Engine *eng, const TokenList *tokens, OutBuf *out, OpError *err);
StatusCode srch_leaderboard(Engine *eng, const TokenList *tokens, OutBuf *out, OpError *err);

/* metrics.c */
int64_t met_trunc_div(int64_t value, int64_t divisor);
int64_t met_mean_bp(int64_t total, int64_t count);
int64_t met_median(const int64_t *values, size_t count);
int64_t met_percentile(const int64_t *values, size_t count, int64_t percent);
int64_t met_outliers(const int64_t *values, size_t count, int64_t center);
StatusCode met_report(Engine *eng, const TokenList *tokens, OutBuf *out, OpError *err);
const char *met_status_name(StatusCode code);
void met_render_error(const OpError *err, char *buf, size_t cap);
void out_init(OutBuf *out);
void out_line(OutBuf *out, const char *fmt, ...);

#endif
