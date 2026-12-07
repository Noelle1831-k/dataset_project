#ifndef SKILL_TREE_COMMON_H
#define SKILL_TREE_COMMON_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define MAX_NODES 256
#define MAX_HISTORY 1400
#define ID_MAX 32
#define TOKEN_MAX 96
#define OUT_LINE_MAX 256
#define MAX_TOKENS 8
#define STATE_MAX 16

typedef enum {
    ST_OK = 0,
    ST_SYNTAX,
    ST_RANGE,
    ST_STATE,
    ST_DUP,
    ST_NOT_FOUND,
    ST_PREREQ,
    ST_BUDGET,
    ST_RANK,
    ST_DEPENDENT,
    ST_COMMAND
} StatusCode;

typedef struct {
    char id[ID_MAX];
    char prereq[ID_MAX];
    int tier;
    int max_rank;
    int ranks;
    int64_t cost;
} Node;

typedef struct {
    bool initialized;
    int64_t budget;
    int node_count;
    Node nodes[MAX_NODES];
} GameState;

typedef struct {
    int count;
    Node nodes[MAX_NODES];
} NodeList;

typedef struct {
    int count;
    Node nodes[MAX_NODES];
} Registry;

typedef struct {
    bool initialized;
    int64_t budget;
    Registry reg;
} Engine;

typedef struct {
    GameState *states;
    int count;
    int capacity;
} Journal;

typedef struct {
    int count;
    char items[MAX_TOKENS][TOKEN_MAX];
} TokenList;

typedef struct {
    int maxed;
    int learned;
    int locked;
    int available;
} StatusCounts;

typedef struct {
    int64_t nodes;
    int64_t maxed;
    int64_t learned;
    int64_t locked;
    int64_t available;
    int64_t budget;
    int64_t spent;
    int64_t left;
    int64_t completion_bp;
    int64_t avg_tier_bp;
    int64_t median_cost;
    int64_t p90_cost;
    int64_t outliers;
} ReportValues;

int lex_split(const char *line, TokenList *tokens);
StatusCode lex_parse_i64(const char *token, int64_t low, int64_t high, int64_t *value);
StatusCode lex_parse_id(const char *token, char out[ID_MAX]);
StatusCode lex_parse_state(const char *token, char out[STATE_MAX]);
int lex_decode_pair(const char *token, const char *key, char out[ID_MAX]);
const char *status_text(StatusCode status);

int64_t dom_score(const Node *node);
const char *dom_status(const Node *node, const Node *prereq);
int64_t dom_need_ranks(const Node *node, const Node *prereq);
bool dom_prereq_ready(const Node *node, const Node *prereq);

void reg_init(Registry *reg);
Node *reg_find(Registry *reg, const char *id);
const Node *reg_find_const(const Registry *reg, const char *id);
bool reg_add(Registry *reg, const Node *node);
int64_t reg_total_spent(const Registry *reg);
StatusCounts reg_status_counts(const Registry *reg);
void reg_load(Registry *reg, const GameState *state);

void ops_init(Engine *engine, int64_t budget);
bool ops_ready(const Engine *engine);
int64_t ops_remaining(const Engine *engine);
StatusCode ops_register_node(Engine *engine, const char *id, int tier,
                             int64_t cost, int max_rank, const char *prereq);
StatusCode ops_learn(Engine *engine, const char *id, int ranks);
StatusCode ops_unlearn(Engine *engine, const char *id, int ranks);
const char *ops_node_status(const Engine *engine, const Node *node);
int64_t ops_missing_ranks(const Engine *engine, const Node *node);
void ops_snapshot(const Engine *engine, GameState *state);
void ops_restore(Engine *engine, const GameState *state);

bool jrn_init(Journal *journal, int capacity);
void jrn_free(Journal *journal);
void jrn_reset(Journal *journal, const Engine *engine);
bool jrn_record(Journal *journal, const Engine *engine);
bool jrn_has_baseline(const Journal *journal);
StatusCode jrn_rollback(Journal *journal, Engine *engine, int64_t steps);

void srch_filter(const Engine *engine, int tier, bool tier_all,
                 const char *state, NodeList *out);
void srch_top(const Engine *engine, int64_t limit, NodeList *out);

void met_calculate(const Engine *engine, ReportValues *values);
void met_render_node(const Node *node, const char *status, int64_t missing,
                     char out[OUT_LINE_MAX]);
void met_render_report(const ReportValues *values, char out[512]);

#endif
