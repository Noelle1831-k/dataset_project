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

#define MAX_NODES 512
#define MAX_REVISIONS 2048
#define MAX_PAIRS 16
#define MAX_TOKEN 96

typedef enum {
    ST_OK = 0,
    ST_BAD_ARG,
    ST_BAD_VALUE,
    ST_SYNTAX,
    ST_EXISTS,
    ST_NOT_FOUND,
    ST_NO_REV,
    ST_UNKNOWN_CMD,
    ST_LIMIT
} StatusCode;

typedef struct {
    char key[32];
    char value[64];
} Pair;

typedef struct {
    Pair items[MAX_PAIRS];
    int count;
} PairList;

typedef struct {
    char id[33];
    char ip[16];
    char zone[17];
    char kind[8];
    char state[16];
    int64_t risk;
} Node;

typedef struct {
    Node nodes[MAX_NODES];
    int count;
} Registry;

typedef struct {
    Node *nodes;
    int count;
} Snapshot;

typedef struct {
    Snapshot states[MAX_REVISIONS];
    int len;
    int64_t version;
} Journal;

typedef struct {
    int has_zone;
    int has_kind;
    int has_state;
    int has_min;
    int has_max;
    char zone[17];
    char kind[8];
    char state[16];
    char sort[8];
    char order[8];
    int64_t min_risk;
    int64_t max_risk;
    int64_t limit;
} FilterQuery;

StatusCode lex_command(const char *line, char command[32]);
StatusCode lex_pairs(const char *line, PairList *pairs);
const char *lex_find(const PairList *pairs, const char *key);
StatusCode lex_int(const char *raw, int64_t *value, int64_t low, int64_t high);
StatusCode lex_require(const PairList *pairs, const char *allowed[], int nallowed,
                       const char *required[], int nrequired);
const char *lex_status_name(StatusCode status);

int dom_valid_token(const char *text, size_t limit);
Node *dom_build_node(const PairList *pairs, Node *node);
StatusCode dom_parse_state(const char *raw, char state[16]);
const char *dom_severity(int64_t risk, const char *state);

void reg_init(Registry *registry);
StatusCode reg_add(Registry *registry, const Node *node);
Node *reg_get(Registry *registry, const char *node_id);
int reg_remove(Registry *registry, const char *node_id);
int reg_count(const Registry *registry);
int reg_copy(const Registry *registry, Node *out, int capacity);
Snapshot reg_snapshot(const Registry *registry);
void reg_restore(Registry *registry, const Snapshot *snapshot);
void reg_dispose_snapshot(Snapshot *snapshot);

void jrn_init(Journal *journal);
StatusCode jrn_commit(Journal *journal, const Registry *registry);
StatusCode jrn_rollback(Journal *journal, int64_t target, Registry *registry);
void jrn_dispose(Journal *journal);

StatusCode ops_register(Registry *registry, Journal *journal, const PairList *pairs);
StatusCode ops_update(Registry *registry, Journal *journal, const PairList *pairs);
StatusCode ops_remove(Registry *registry, Journal *journal, const PairList *pairs);
StatusCode ops_rollback(Registry *registry, Journal *journal, const PairList *pairs);

StatusCode srch_run(const Registry *registry, const PairList *pairs);

void met_format_node(const Node *node, int64_t revision, char *buffer, size_t capacity);
void met_report(const Node *nodes, int count, int64_t revision);

#endif
