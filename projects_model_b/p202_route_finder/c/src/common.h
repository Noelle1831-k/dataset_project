#ifndef P202_COMMON_H
#define P202_COMMON_H
#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define MAX_NAME_LEN 16
#define MAX_ROADS 512
#define MAX_NODES 1024
#define MAX_HISTORY 1024
#define MAX_TOKENS 64
#define INPUT_LINE_MAX 4096
#define OUT_LINE_MAX 12288
#define MAX_OUT_LINES 64
#define MAX_ROUTE_NODES 513

typedef enum {
    ST_OK = 0, ST_BAD_ARG, ST_BAD_ID, ST_BAD_FIELD, ST_BAD_MODE,
    ST_DUP_ID, ST_NOT_FOUND, ST_NO_ROUTE, ST_ROLLBACK_RANGE,
    ST_EMPTY_JOURNAL, ST_UNKNOWN_CMD
} StatusCode;

typedef struct {
    char id[MAX_NAME_LEN + 1];
    char src[MAX_NAME_LEN + 1];
    char dst[MAX_NAME_LEN + 1];
    int64_t distance;
    int64_t traffic;
    int64_t quality;
} Road;

typedef struct {
    Road roads[MAX_ROADS];
    int count;
} Registry;

typedef enum { JK_ADD, JK_REMOVE, JK_UPDATE } JournalKind;

typedef struct {
    JournalKind kind;
    Road road;
} JournalEntry;

typedef struct {
    JournalEntry entries[MAX_HISTORY];
    int count;
} Journal;

typedef struct {
    bool has_from;
    bool has_to;
    char from_node[MAX_NAME_LEN + 1];
    char to_node[MAX_NAME_LEN + 1];
    int64_t min_quality;
    int64_t max_traffic;
    int64_t limit;
} FilterCriteria;

typedef struct {
    int64_t cost;
    int64_t distance;
    int hops;
    char nodes[MAX_ROUTE_NODES][MAX_NAME_LEN + 1];
    int node_count;
} RouteResult;

typedef struct {
    Road road;
    int64_t score;
} RankItem;

typedef struct {
    int64_t roads;
    int64_t nodes;
    int64_t distance;
    int64_t avg_quality;
    int64_t median_traffic;
    int64_t p90_traffic;
    char top[MAX_NAME_LEN + 1];
} ReportData;

typedef struct {
    int count;
    char lines[MAX_OUT_LINES][OUT_LINE_MAX];
} Output;

typedef struct {
    Registry *reg;
    Journal *journal;
} Engine;

extern const char *ROAD_FIELDS[3];
extern const int ROAD_FIELD_COUNT;

const char *lex_status_code(StatusCode status);
bool lex_valid_name(const char *text);
bool lex_parse_int(const char *text, int64_t low, int64_t high, int64_t *out);
int lex_tokenize(char *line, char **tokens, int max_tokens);
bool lex_pair(char *token, char **key, char **value);
StatusCode lex_decode_fields(char **tokens, int count, const char *allowed[],
                             int allowed_count, char **keys, char **vals,
                             int *field_count);

bool dom_bounds(const char *field, int64_t *low, int64_t *high);
bool dom_route_mode(const char *mode);
bool dom_rank_mode(const char *mode);
Road dom_make(const char *id, const char *src, const char *dst,
              int64_t distance, int64_t traffic, int64_t quality);
bool dom_road_valid(const Road *road);
bool dom_set_value(Road *road, const char *field, int64_t value);
int64_t dom_get_value(const Road *road, const char *field);
void dom_render(const Road *road, char *buffer, size_t size);

void reg_init(Registry *reg);
Road *reg_find(Registry *reg, const char *id);
bool reg_insert(Registry *reg, const Road *road);
bool reg_remove(Registry *reg, const char *id, Road *removed);
bool reg_replace(Registry *reg, const Road *road);
int reg_all(Registry *reg, Road *out, int max);
int reg_outgoing(Registry *reg, const char *node, Road *out, int max);
int reg_node_count(Registry *reg);
int reg_size(Registry *reg);

void jrn_init(Journal *journal);
void jrn_record(Journal *journal, JournalKind kind, const Road *road);
StatusCode jrn_rewind(Journal *journal, int64_t count,
                      JournalEntry *undone, int *undone_count);

bool srch_route(Registry *reg, const char *start, const char *goal,
                const char *mode, RouteResult *result);
int srch_filter(Registry *reg, const FilterCriteria *criteria,
                Road *out, int max);
int64_t met_efficiency(const Road *road);
int64_t met_score(const Road *road, const char *mode);
int srch_leaderboard(Registry *reg, const char *mode, int64_t limit,
                     RankItem *out, int max);
ReportData met_build(Registry *reg);
void met_render(const ReportData *data, char *buffer, size_t size);

void out_reset(Output *out);
void out_add(Output *out, const char *format, ...);
void out_error(Output *out, StatusCode status);

void ops_init(Engine *engine, Registry *reg, Journal *journal);
void ops_add(Engine *engine, char **args, int argc, Output *out);
void ops_update(Engine *engine, char **args, int argc, Output *out);
void ops_remove(Engine *engine, char **args, int argc, Output *out);
void ops_inspect(Engine *engine, char **args, int argc, Output *out);
void ops_route(Engine *engine, char **args, int argc, Output *out);
void ops_filter(Engine *engine, char **args, int argc, Output *out);
void ops_leaderboard(Engine *engine, char **args, int argc, Output *out);
void ops_rollback(Engine *engine, char **args, int argc, Output *out);
void ops_report(Engine *engine, char **args, int argc, Output *out);

#endif
