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

#define MAX_ACTIONS 1024
#define MAX_SNAPSHOTS 1024
#define MAX_TOKENS 32
#define MAX_PARAMS 16
#define KIND_COUNT 5

#define PRICE_MIN 5000
#define PRICE_MAX 15000
#define MARKET_MIN 0
#define MARKET_MAX 20000
#define HIRE_MAX 50
#define STEP_MAX 50
#define MONEY_MAX 1000000000000LL
#define REV_MAX 10000000LL
#define AMOUNT_MAX 1000000000LL
#define TURN_START 1
#define UNDO_MAX 1024

typedef enum {
    ST_OK = 0,
    ST_BAD_ARG,
    ST_NOT_FOUND,
    ST_EMPTY,
    ST_NOT_INIT,
    ST_ALREADY_INIT,
    ST_BANKRUPT,
    ST_UNKNOWN_KIND
} StatusCode;

typedef enum {
    KIND_INVEST = 0,
    KIND_PRICE,
    KIND_HIRE,
    KIND_CUT,
    KIND_MARKET
} ActionKind;

typedef enum { ACT_OK = 0, ACT_VOID = 1 } ActionStatus;

typedef struct {
    int64_t id;
    ActionKind kind;
    int64_t amount;
    int64_t turn;
    ActionStatus status;
} Action;

typedef struct {
    int64_t cash;
    int64_t revenue;
    int64_t opex;
    int64_t price_bp;
    int64_t staff;
    int64_t market_bp;
    int64_t turn;
    bool bankrupt;
} Company;

typedef struct {
    char raw[128];
    char key[64];
    char value[64];
    bool has_value;
} Token;

typedef struct {
    char key[48];
    char value[96];
} Param;

typedef struct {
    Param items[MAX_PARAMS];
    int count;
} ParamMap;

typedef struct {
    Action items[MAX_ACTIONS];
    size_t count;
    int64_t next_id;
} Registry;

typedef struct {
    Company snapshots[MAX_SNAPSHOTS];
    size_t depth;
} Journal;

typedef struct {
    Company company;
    Registry registry;
    Journal journal;
    bool ready;
    int64_t last_reverted;
    int64_t last_action_id;
    char alerts[96];
    int alert_count;
} Engine;

typedef struct {
    int64_t count;
    int64_t sum;
    int64_t mean;
    int64_t median;
    int64_t p90;
    int64_t max;
    int64_t min;
    int64_t outliers;
} Stats;

typedef struct {
    bool has_kind;
    ActionKind kind;
    bool has_low;
    int64_t low;
    bool has_high;
    int64_t high;
    char status[8];
    char mode[8];
    int64_t limit;
} QueryOptions;

int lex_split(const char *line, Token *tokens, int max_tokens);
void lex_args(const Token *tokens, int count, char *command, size_t cmd_cap,
              ParamMap *params);
const char *lex_param(const ParamMap *params, const char *name);
bool lex_i64(const char *text, int64_t *out);
int64_t lex_idiv(int64_t a, int64_t b);
int64_t lex_clamp(int64_t value, int64_t low, int64_t high);
void lex_upper(char *dst, size_t cap, const char *src);
void lex_lower(char *dst, size_t cap, const char *src);

const char *dom_kind_name(ActionKind kind);
bool dom_kind_of(const char *text, ActionKind *out);
void dom_create(Company *company, int64_t cash, int64_t revenue, int64_t opex);
int64_t dom_revenue_rate(const Company *company);
int64_t dom_profit_rate(const Company *company);
int64_t dom_score(const Company *company);
int64_t dom_margin_bp(const Company *company);
const char *dom_verdict(const Company *company);
const char *dom_status_label(const Company *company);
StatusCode dom_validate(const Company *company, ActionKind kind, int64_t amount);
void dom_apply(Company *company, ActionKind kind, int64_t amount);

void reg_init(Registry *reg);
Action *reg_add(Registry *reg, ActionKind kind, int64_t amount, int64_t turn);
size_t reg_count(const Registry *reg);
size_t reg_active_count(const Registry *reg);
const Action *reg_find(const Registry *reg, int64_t id);
int64_t reg_active_total(const Registry *reg);
int reg_void_last(Registry *reg, size_t n);

void jrn_init(Journal *journal);
bool jrn_record(Journal *journal, const Company *company);
bool jrn_can_undo(const Journal *journal, size_t n);
bool jrn_rollback(Journal *journal, size_t n, Company *out);

void ops_init_engine(Engine *engine);
StatusCode ops_init(Engine *engine, int64_t cash, int64_t revenue, int64_t opex);
StatusCode ops_act(Engine *engine, const char *kind_text, int64_t amount);
StatusCode ops_step(Engine *engine, int64_t count);
StatusCode ops_undo(Engine *engine, int64_t count);
StatusCode ops_report(Engine *engine);

size_t srch_run(const Registry *reg, const QueryOptions *opts,
                const Action *rows[], size_t max_rows);

void met_compute(const Registry *reg, Stats *out);
size_t met_rank_index(size_t count, size_t numerator, size_t denominator);

const char *status_code(StatusCode code);
void fmt_err(char *buf, size_t cap, StatusCode code);
void fmt_init(char *buf, size_t cap, const Company *company);
void fmt_act(char *buf, size_t cap, const Engine *engine);
void fmt_step(char *buf, size_t cap, const Company *company);
void fmt_undo(char *buf, size_t cap, const Engine *engine);
void fmt_stats(char *buf, size_t cap, const Stats *stats);
void fmt_report(char *buf, size_t cap, const Engine *engine);
int fmt_query(char *buf, size_t cap, const Action *rows[], size_t count);

#endif
