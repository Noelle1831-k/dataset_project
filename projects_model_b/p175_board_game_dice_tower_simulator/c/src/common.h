#ifndef DICE_TOWER_COMMON_H
#define DICE_TOWER_COMMON_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define LEX_MAX_TOKENS 16
#define LEX_CMD_CAP 32
#define LEX_KEY_CAP 32
#define LEX_VALUE_CAP 64
#define DICE_MAX 6
#define REPLY_LINE_CAP 512

typedef enum {
    ST_OK = 0,
    ST_BAD_ARG,
    ST_NOT_FOUND,
    ST_EMPTY,
    ST_STATE,
    ST_RANGE
} StatusCode;

typedef struct {
    int64_t seed;
    int64_t players;
    int64_t dice;
    int64_t sides;
} DomConfig;

typedef struct {
    int64_t seq;
    int player;
    int64_t round;
    int dice[DICE_MAX];
    int dice_count;
    int64_t total;
    int64_t seed_before;
    int64_t seed_after;
} DomRoll;

typedef struct {
    DomConfig config;
    bool ready;
    int64_t seed;
    DomRoll *rolls;
    size_t count;
    size_t capacity;
    int64_t *scores;
    size_t score_count;
} Registry;

typedef struct {
    DomRoll *entries;
    size_t count;
    size_t capacity;
} Journal;

typedef struct {
    bool has_player;
    int64_t player;
    int64_t minimum;
    int64_t maximum;
    bool descending;
    int64_t limit;
} FilterSpec;

typedef struct {
    char command[LEX_CMD_CAP];
    int count;
    char raw[LEX_MAX_TOKENS][LEX_KEY_CAP + LEX_VALUE_CAP + 2];
    char keys[LEX_MAX_TOKENS][LEX_KEY_CAP];
    char values[LEX_MAX_TOKENS][LEX_VALUE_CAP];
} LexLine;

typedef struct {
    char **rows;
    size_t count;
    size_t capacity;
} Reply;

StatusCode lex_tokenize(const char *line, LexLine *out);
bool lex_decode_int(const char *text, int64_t *out);
bool lex_check_keys(LexLine *line, const char *const *allowed, int allowed_count,
                    char error[8]);

void dom_defaults(DomConfig *config);
bool dom_assign(DomConfig *config, const char *key, int64_t value);
bool dom_validate(const DomConfig *config);
int64_t dom_advance_seed(int64_t seed);
void dom_roll_values(int64_t seed, int count, int sides, int values[DICE_MAX],
                     int *value_count, int64_t *after);
void dom_build_roll(DomRoll *roll, int64_t seq, int player, int players,
                    const int values[DICE_MAX], int value_count, int64_t after);
int dom_player_id(int64_t turn, int players);

void reg_init(Registry *registry);
bool reg_reset(Registry *registry, const DomConfig *config);
bool reg_add_roll(Registry *registry, const DomRoll *record);
bool reg_undo_roll(Registry *registry, DomRoll *record);
size_t reg_count(const Registry *registry);
int reg_next_player(const Registry *registry);
int64_t reg_next_round(const Registry *registry);
void reg_score_text(const Registry *registry, char text[LEX_VALUE_CAP]);
void reg_dispose(Registry *registry);

void jrn_init(Journal *journal);
void jrn_clear(Journal *journal);
bool jrn_record(Journal *journal, const DomRoll *roll);
bool jrn_undo(Journal *journal, DomRoll *roll);
size_t jrn_depth(const Journal *journal);
const DomRoll *jrn_last(const Journal *journal);
bool jrn_replay(Journal *journal, Registry *registry);
void jrn_dispose(Journal *journal);

StatusCode ops_initialize(Registry *registry, Journal *journal, int64_t *sequence,
                          LexLine *line, Reply *reply);
StatusCode ops_roll(Registry *registry, Journal *journal, int64_t *sequence, Reply *reply);
StatusCode ops_undo(Registry *registry, Journal *journal, int64_t *sequence, Reply *reply);
StatusCode ops_state(const Registry *registry, Reply *reply);

StatusCode srch_parse_filter(LexLine *line, FilterSpec *spec, char error[8]);
bool srch_validate(const FilterSpec *spec, int players);
bool srch_match(const DomRoll *roll, const FilterSpec *spec);
void srch_sort(DomRoll *rows, size_t count, bool descending);
size_t srch_select(const Registry *registry, const FilterSpec *spec, DomRoll *selected,
                   size_t capacity);
StatusCode srch_render(const DomRoll *rows, size_t count, Reply *reply);

void rpl_init(Reply *reply);
bool rpl_add(Reply *reply, const char *text);
void rpl_free(Reply *reply);

int64_t met_mean_floor(int64_t total, int64_t count);
int64_t met_median(int64_t *values, size_t count);
int64_t met_percentile(int64_t *values, size_t count, int percent);
void met_sort_ints(int64_t *values, size_t count);
StatusCode met_render_stats(const DomRoll *records, size_t count, int players, Reply *reply);

#endif
