#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>
#include <errno.h>

#define MAX_LINE 512
#define MAX_ID 16
#define MAX_TERRAIN 12
#define MAX_FIELDS 6
#define MAX_PROVINCES 12
#define MAX_ARMIES 128
#define MAX_HISTORY 700
#define MAX_OWNERS 32
#define MAX_RESULTS 32
#define MAX_BUFFER 320

typedef enum { ST_OK = 0, ST_BAD_ARG, ST_NOT_FOUND, ST_EMPTY } StatusCode;

typedef struct {
    char pid[8];
    int index;
    char terrain[MAX_TERRAIN];
    char owner[MAX_ID];
    int64_t garrison;
    int64_t value;
} Province;

typedef struct {
    char aid[MAX_ID];
    char owner[MAX_ID];
    int64_t strength;
    char location[MAX_ID];
} Army;

typedef struct {
    bool initialized;
    int64_t turn;
    int province_count;
    int army_count;
    Province provinces[MAX_PROVINCES];
    Army armies[MAX_ARMIES];
} Registry;

typedef struct {
    char key[24];
    char value[32];
} Field;

typedef struct {
    char verb[MAX_ID];
    Field fields[MAX_FIELDS];
    int field_count;
    char error[24];
} Request;

typedef struct {
    bool has_owner;
    bool has_terrain;
    bool has_status;
    bool has_min_garrison;
    char owner[MAX_ID];
    char terrain[MAX_TERRAIN];
    char status[12];
    int64_t min_garrison;
} FilterSet;

typedef struct {
    StatusCode status;
    char error[24];
    int64_t turn;
    int64_t provinces;
    char army[MAX_ID];
    char owner[MAX_ID];
    char result[MAX_ID];
    char target[8];
    char province_owner[MAX_ID];
    int64_t strength;
    int64_t garrison;
} Mutation;

typedef struct {
    char owner[MAX_ID];
    int64_t score;
    int64_t provinces;
    int64_t armies;
    int64_t strength;
    int64_t garrison;
} OwnerRank;

typedef struct {
    int64_t mean;
    int64_t median;
    int64_t p90;
    int64_t total;
} Summary;

typedef struct {
    char label[MAX_ID];
    Registry state;
} JournalEntry;

typedef struct {
    int count;
    JournalEntry entries[MAX_HISTORY];
} Journal;

int lex_parse_request(const char *line, Request *request);
bool lex_parse_integer(const char *raw, int64_t low, int64_t high, int64_t *value, char *error);
bool lex_parse_identifier(const char *raw, char *output, char *error);
const char *lex_field(const Request *request, const char *key);
bool lex_unknown(const Request *request, const char *const allowed[], int count);
bool lex_missing(const Request *request, const char *const required[], int count);

void dom_build_province(int index, Province *province);
int64_t dom_terrain_bonus(const char *terrain, bool defense);
const char *dom_status(const Province *province);
int64_t dom_attack_power(const Army *army, const Province *province);
int64_t dom_defense_power(const Province *province);

void reg_init(Registry *registry);
void reg_create_world(Registry *registry, int count);
Army *reg_add_army(Registry *registry, const char *aid, const char *owner, int64_t strength);
Province *reg_get_province(Registry *registry, const char *pid);
Army *reg_get_army(Registry *registry, const char *aid);
void reg_remove_army(Registry *registry, const char *aid);
int reg_owner_names(const Registry *registry, char names[][MAX_ID], int max_names);
void reg_totals(const Registry *registry, int64_t *provinces, int64_t *armies, int64_t *garrison);

void jrn_clear(Journal *journal);
bool jrn_record(Journal *journal, const char *label, const Registry *registry);
char *jrn_rollback(Journal *journal, Registry *registry, int steps, int *depth);

void ops_initialize(Registry *registry, Journal *journal, const char *count_raw, Mutation *result);
void ops_register(Registry *registry, Journal *journal, const char *aid, const char *owner,
                  const char *strength_raw, Mutation *result);
void ops_act(Registry *registry, Journal *journal, const char *aid, const char *pid, Mutation *result);

int srch_filter(const Registry *registry, const FilterSet *filters, Province *out, int max_results);
int srch_rankings(const Registry *registry, OwnerRank *out, int max_results);
int srch_top(int count, int top);

void met_summary(const int64_t *scores, int count, Summary *summary);
void met_province(const Province *province, char *buffer, size_t size);
void met_rank(int position, const OwnerRank *row, char *buffer, size_t size);
void met_header(int64_t provinces, int64_t armies, int ranking_count, const Summary *summary,
                char *buffer, size_t size);
