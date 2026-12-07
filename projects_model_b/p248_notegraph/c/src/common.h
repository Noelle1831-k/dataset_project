#ifndef NOTEGRAPH_COMMON_H
#define NOTEGRAPH_COMMON_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define NG_MAX_NODES 1024
#define NG_MAX_EDGES 4096
#define NG_MAX_SNAPSHOTS 1200
#define NG_MAX_ARGS 16
#define NG_LINE_MAX 4096
#define NG_ID_MAX 32
#define NG_LABEL_MAX 48

typedef enum {
  ST_OK = 0, ST_SYNTAX, ST_BAD_ARG, ST_NOT_FOUND,
  ST_EXISTS, ST_EMPTY, ST_UNKNOWN_CMD
} StatusCode;

const char *ng_status_text(StatusCode status);

typedef struct {
  char id[NG_ID_MAX + 1];
  char label[NG_LABEL_MAX + 1];
  char color[16];
  int weight;
} Node;

typedef struct {
  char src[NG_ID_MAX + 1];
  char dst[NG_ID_MAX + 1];
  char label[NG_LABEL_MAX + 1];
  int weight;
} Edge;

typedef struct {
  int incoming;
  int outgoing;
  int in_weight;
  int out_weight;
} Incident;

typedef struct {
  Node nodes[NG_MAX_NODES];
  Edge edges[NG_MAX_EDGES];
  int node_count;
  int edge_count;
} Registry;

typedef struct {
  char key[16];
  char value[64];
} NamedArg;

typedef struct {
  char command[16];
  NamedArg args[NG_MAX_ARGS];
  int arg_count;
} LexedLine;

StatusCode lex_parse_line(const char *line, LexedLine *out, bool *present);
StatusCode lex_require_args(const LexedLine *line, const char *const allowed[],
                            const char *const required[]);
bool lex_has_arg(const LexedLine *line, const char *key);
const char *lex_arg_value(const LexedLine *line, const char *key);
int lex_read_int(const LexedLine *line, const char *key, bool has_default,
                 int default_value, int low, int high, StatusCode *status);
const char *lex_read_enum(const LexedLine *line, const char *key,
                          const char *const choices[], int choice_count,
                          const char *default_value, StatusCode *status);
const char *lex_read_id(const LexedLine *line, const char *key, bool required,
                        StatusCode *status);
const char *lex_read_label(const LexedLine *line, const char *key, bool required,
                           StatusCode *status);

bool dom_is_identifier(const char *value);
bool dom_is_label(const char *value);
bool dom_is_color(const char *value);
StatusCode dom_make_node(const char *id, const char *label, const char *color,
                         int weight, Node *out);
StatusCode dom_make_edge(const char *src, const char *dst, const char *label,
                         int weight, Edge *out);
StatusCode dom_apply_update(Node *node, const char *label, bool has_label,
                            const char *color, bool has_color,
                            int weight, bool has_weight);

void reg_init(Registry *registry);
int reg_find_node(const Registry *registry, const char *id);
int reg_find_edge(const Registry *registry, const char *src, const char *dst);
StatusCode reg_add_node(Registry *registry, const Node *node);
StatusCode reg_add_edge(Registry *registry, const Edge *edge);
StatusCode reg_remove_node(Registry *registry, const char *id);
StatusCode reg_remove_edge(Registry *registry, const char *src, const char *dst);
Incident reg_incident(const Registry *registry, const char *id);
int64_t reg_influence(const Registry *registry, const Node *node);

typedef enum { SNAP_ADD_NODE, SNAP_ADD_EDGE, SNAP_UPDATE, SNAP_REMOVE } SnapKind;

typedef struct {
  SnapKind kind;
  Node node;
  Edge edge;
  int incident_count;
  Edge incident[];
} Snapshot;

typedef struct {
  Snapshot *items[NG_MAX_SNAPSHOTS];
  int count;
} Journal;

typedef struct {
  Registry registry;
  Journal journal;
} Engine;

void jrn_init(Journal *journal);
Snapshot *jrn_capture_add_node(const Node *node);
Snapshot *jrn_capture_add_edge(const Edge *edge);
Snapshot *jrn_capture_update(const Node *old_node);
Snapshot *jrn_capture_remove(const Registry *registry, const char *id);
void jrn_remember(Journal *journal, Snapshot *snapshot);
int jrn_available(const Journal *journal);
StatusCode jrn_rollback(Registry *registry, Journal *journal, int steps);
void jrn_free(Journal *journal);

void ops_init(Engine *engine);
StatusCode ops_add(Engine *engine, const LexedLine *line);
StatusCode ops_link(Engine *engine, const LexedLine *line);
StatusCode ops_update(Engine *engine, const LexedLine *line);
StatusCode ops_remove(Engine *engine, const LexedLine *line);
StatusCode ops_rollback(Engine *engine, const LexedLine *line);

StatusCode srch_filter(const Registry *registry, const LexedLine *line);
StatusCode met_report(const Registry *registry, const LexedLine *line);

#endif
