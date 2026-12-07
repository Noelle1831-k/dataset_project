#ifndef CITY_MAPPER_COMMON_H
#define CITY_MAPPER_COMMON_H
#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define LEX_MAX_FIELDS 12
#define LEX_KEY_CAP 16
#define LEX_VALUE_CAP 32
#define LEX_COMMAND_CAP 20
#define DOM_ID_CAP 16
#define DOM_MODE_CAP 8
#define DOM_STATUS_CAP 8
#define LABEL_CAP 2048
#define JOURNAL_MAX_DEPTH 1200

typedef enum {
    ST_OK = 0,
    ST_SYNTAX,
    ST_BAD_ARG,
    ST_DUPLICATE,
    ST_NOT_FOUND,
    ST_EMPTY,
    ST_NO_ROUTE,
    ST_UNKNOWN
} StatusCode;

typedef struct {
    char key[LEX_KEY_CAP];
    char value[LEX_VALUE_CAP];
} Field;

typedef struct {
    bool has_command;
    char command[LEX_COMMAND_CAP];
    Field fields[LEX_MAX_FIELDS];
    size_t field_count;
} Line;

typedef struct {
    char id[DOM_ID_CAP];
    int64_t zone;
    int64_t hub;
} Station;

typedef struct {
    char id[DOM_ID_CAP];
    char from[DOM_ID_CAP];
    char to[DOM_ID_CAP];
    char mode[DOM_MODE_CAP];
    char status[DOM_STATUS_CAP];
    int64_t minutes;
    int64_t distance;
    int64_t fare;
    int64_t emission;
    int64_t traffic;
} Route;

typedef struct {
    Station *stations;
    size_t station_count;
    size_t station_cap;
    Route *routes;
    size_t route_count;
    size_t route_cap;
} Registry;

typedef struct {
    Registry *states;
    size_t state_count;
    size_t state_cap;
} Journal;

typedef struct {
    Registry *registry;
    Journal *journal;
} Engine;

typedef struct {
    int64_t primary;
    int64_t minutes;
    int64_t fare;
    int64_t emission;
    int64_t hops;
    char route_path[LABEL_CAP];
    char station_path[LABEL_CAP];
    char token_path[LABEL_CAP];
} PathLabel;

typedef struct {
    char station[DOM_ID_CAP];
    PathLabel label;
    bool settled;
} LabelEntry;

typedef struct {
    bool has_id;
    bool has_mode;
    bool has_status;
    bool has_origin;
    bool has_target;
    char id[DOM_ID_CAP];
    char mode[DOM_MODE_CAP];
    char status[DOM_STATUS_CAP];
    char origin[DOM_ID_CAP];
    char target[DOM_ID_CAP];
    int64_t min_minutes;
    int64_t max_minutes;
    int64_t min_fare;
    int64_t max_fare;
    char sort_key[DOM_ID_CAP];
    char order[DOM_STATUS_CAP];
    int64_t limit;
} RouteQuery;

typedef struct {
    int64_t routes;
    int64_t stations;
    int64_t avg;
    int64_t median;
    int64_t p90;
    int64_t fare;
    int64_t distance;
    int64_t emission;
} ReportStats;

const char *status_name(StatusCode status);
int lex_parse(char *text, Line *out);
bool lex_has(const Line *line, const char *key);
const char *lex_text(const Line *line, const char *key);
StatusCode lex_int(const Line *line, const char *key, bool required, int64_t fallback,
                   int64_t *out);
StatusCode lex_ensure_keys(const Line *line, const char *const *allowed, size_t allowed_count);

bool dom_valid_id(const char *value);
StatusCode dom_check_int(int64_t value, int64_t low, int64_t high, int64_t *out);
StatusCode dom_mode(const char *value, char *out);
StatusCode dom_status(const char *value, char *out);
StatusCode dom_build_station(const Line *line, Station *out);
StatusCode dom_build_route(const Line *line, Route *out);
int64_t dom_effective_minutes(const Route *route);

void reg_init(Registry *registry);
void reg_free(Registry *registry);
bool reg_has_any(const Registry *registry, const char *id);
StatusCode reg_add_station(Registry *registry, const Station *station);
StatusCode reg_add_route(Registry *registry, const Route *route);
StatusCode reg_replace_route(Registry *registry, const Route *route);
const Station *reg_station(const Registry *registry, const char *id);
const Route *reg_route(const Registry *registry, const char *id);
void reg_remove_route(Registry *registry, const char *id);
size_t reg_remove_station(Registry *registry, const char *id);
StatusCode reg_copy(Registry *target, const Registry *source);

StatusCode jrn_init(Journal *journal, const Registry *initial);
void jrn_free(Journal *journal);
StatusCode jrn_record(Journal *journal, const Registry *state);
int64_t jrn_depth(const Journal *journal);
StatusCode jrn_rollback(Journal *journal, int64_t steps, Registry *current);

StatusCode eng_init(Engine *engine, Registry *registry, Journal *journal);
StatusCode ops_register(Engine *engine, const Line *line);
StatusCode ops_update(Engine *engine, const Line *line);
StatusCode ops_remove(Engine *engine, const Line *line);
StatusCode ops_plan(Engine *engine, const Line *line);
StatusCode ops_rollback(Engine *engine, const Line *line);

StatusCode srch_query(const Line *line, RouteQuery *query);
bool srch_match(const Route *route, const RouteQuery *query);
StatusCode srch_select(const Registry *registry, const RouteQuery *query,
                       Route **selected, size_t *selected_count);

ReportStats met_summarize(const Registry *registry, const Route *routes, size_t count);
void met_print_report(const ReportStats *stats);
void met_print_filter(const Route *routes, size_t count);

#endif
