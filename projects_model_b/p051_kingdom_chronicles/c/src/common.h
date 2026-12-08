#ifndef KINGDOM_COMMON_H
#define KINGDOM_COMMON_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define ASSET_COUNT 4
#define MAX_LEVEL 12
#define MAX_TROOPS 50000
#define MIN_MARCH 100
#define MAX_TERRITORY 99
#define MAX_RESOURCE 1000000
#define MAX_QUERY 1000000000
#define MAX_JOURNAL 2048
#define MAX_TOKENS 64

typedef enum {
    ST_OK = 0,
    ST_BAD_ARG,
    ST_NOT_FOUND,
    ST_EMPTY,
    ST_SYNTAX,
    ST_RANGE,
    ST_DUP,
    ST_LIMIT,
    ST_FUNDS
} StatusCode;

typedef struct {
    char kid[16];
    char house[13];
    int64_t gold;
    int64_t grain;
    int64_t troops;
    int64_t assets[ASSET_COUNT];
    bool held[100];
    bool active;
} Kingdom;

typedef struct {
    Kingdom *items;
    size_t size;
    size_t capacity;
    int64_t turn;
} Registry;

typedef enum {
    JRN_FOUND = 0,
    JRN_DEVELOP,
    JRN_RECRUIT,
    JRN_MARCH
} JournalKind;

typedef struct {
    char kid[16];
    bool has_before;
    Kingdom before;
    JournalKind kind;
    int64_t turn;
} JournalEntry;

typedef struct {
    JournalEntry entries[MAX_JOURNAL];
    size_t head;
    size_t count;
} Journal;

typedef struct {
    char *key;
    char *value;
} Pair;

extern const char *const ASSET_NAMES[ASSET_COUNT];

const char *st_code(StatusCode status);

int lex_split_line(char *line, char *tokens[], int capacity);
bool lex_is_command_word(const char *token);
StatusCode lex_decode_int(const char *text, int64_t low, int64_t high, int64_t *out);
StatusCode lex_decode_id(const char *text, char *out, size_t out_size);
StatusCode lex_decode_house(const char *text, char *out, size_t out_size);
StatusCode lex_decode_asset(const char *text, char *out, size_t out_size);

StatusCode dom_make_kingdom(Kingdom *kingdom, const char *kid, const char *house,
                            int64_t gold, int64_t grain);
int64_t dom_score(const Kingdom *kingdom);
int dom_holdings(const Kingdom *kingdom);
int64_t dom_develop_cost(int64_t level);
int64_t dom_recruit_gold(int64_t troops);
int64_t dom_recruit_grain(int64_t troops);
int64_t dom_march_power(int64_t sent, int64_t barracks, int64_t wall);
int64_t dom_garrison_for(int index);
StatusCode dom_parse_territory(const char *text, int *index, char *name, size_t name_size);
int dom_asset_index(const char *name);

StatusCode reg_init(Registry *registry);
void reg_free(Registry *registry);
size_t reg_size(const Registry *registry);
bool reg_has(const Registry *registry, const char *kid);
Kingdom *reg_get(Registry *registry, const char *kid);
StatusCode reg_add(Registry *registry, const Kingdom *kingdom);
bool reg_remove(Registry *registry, const char *kid);
StatusCode reg_restore(Registry *registry, const char *kid, const Kingdom *kingdom);
void reg_totals(const Registry *registry, int64_t *gold, int64_t *grain, int64_t *troops);

StatusCode jrn_init(Journal *journal);
void jrn_free(Journal *journal);
void jrn_capture(Journal *journal, const char *kid, const Kingdom *before, JournalKind kind,
                 int64_t turn);
size_t jrn_size(const Journal *journal);
StatusCode jrn_rollback(Journal *journal, Registry *registry, int64_t steps, int64_t *restored,
                        int64_t *turn);

StatusCode ops_found(Registry *registry, Journal *journal, const char *kid, const char *house,
                     int64_t gold, int64_t grain);
StatusCode ops_develop(Registry *registry, Journal *journal, const char *kid, const char *asset);
StatusCode ops_recruit(Registry *registry, Journal *journal, const char *kid, int64_t troops);
StatusCode ops_march(Registry *registry, Journal *journal, const char *kid, int index,
                     const char *territory, int64_t sent);

int64_t srch_key_value(const Kingdom *kingdom, int field);
StatusCode srch_leaderboard(Registry *registry, int field, int64_t k, int64_t low, int64_t high);

int64_t met_mean(const int64_t *values, size_t count);
int64_t met_median(const int64_t *values, size_t count);
int64_t met_percentile(const int64_t *values, size_t count, int pct);
int64_t met_outliers(const int64_t *values, size_t count);
void met_print_kingdom(const Kingdom *kingdom);
void met_print_assets(const Kingdom *kingdom);
void met_print_state(const Registry *registry, const Journal *journal);
void met_print_score(const int64_t *scores, size_t count);
void met_print_report(const Registry *registry, const Journal *journal, const int64_t *scores,
                      size_t count);

#endif
