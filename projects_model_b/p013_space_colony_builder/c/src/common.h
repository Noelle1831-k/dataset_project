#ifndef COLONY_COMMON_H
#define COLONY_COMMON_H
#include <ctype.h>
#include <inttypes.h>
#include <limits.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define TOKEN_CAP 64
#define MAX_TOKENS 10
#define ID_CAP 32
#define NAME_CAP 16
#define STRUCT_CAP 5
#define REG_CAP 128
#define SNAP_CAP 40
#define REPLY_CAP 512

typedef enum { ST_OK = 0, ST_BAD_ARG, ST_NOT_FOUND, ST_EMPTY } StatusCode;

typedef struct {
    char id[ID_CAP];
    char planet[NAME_CAP];
    int64_t tick;
    int64_t pop;
    int64_t credits;
    int64_t minerals;
    int64_t food;
    int64_t oxygen;
    int64_t research;
    int nstruct;
    struct {
        char type[NAME_CAP];
        int level;
    } structures[STRUCT_CAP];
} Colony;

typedef struct {
    char tokens[MAX_TOKENS][TOKEN_CAP];
    int n;
} LexLine;

typedef struct {
    int64_t bonus;
    int64_t mineral;
} PlanetInfo;

typedef struct {
    int64_t credits;
    int64_t minerals;
} StructureInfo;

typedef struct {
    Colony items[REG_CAP];
    int n;
} Registry;

typedef struct {
    char id[ID_CAP];
    Colony colony;
} Snapshot;

typedef struct {
    Snapshot snaps[SNAP_CAP];
    int n;
} Journal;

typedef struct {
    int ok;
    char code[NAME_CAP];
    char text[REPLY_CAP];
} Reply;

typedef struct {
    Registry *reg;
    Journal *journal;
} OpsContext;

typedef struct {
    int64_t count;
    int64_t mean;
    int64_t median;
} Summary;

StatusCode lex_tokenize(const char *line, LexLine *out);
void lex_upper(const char *src, char *dst, size_t cap);
void lex_lower(const char *src, char *dst, size_t cap);
bool lex_valid_ident(const char *token);
bool lex_integer(const char *token, int64_t low, int64_t high, int64_t *out);
bool lex_command_known(const char *command);

const PlanetInfo *dom_planet(const char *name);
const StructureInfo *dom_base(const char *kind);
void dom_create(Colony *colony, const char *id, const char *planet);
int dom_structure_index(const Colony *colony, const char *kind);
int64_t dom_structure_level(const Colony *colony, const char *kind);
int64_t dom_capacity(const Colony *colony);
int64_t dom_score(const Colony *colony);
bool dom_invariants(const Colony *colony);

void reg_init(Registry *reg);
Colony *reg_find(Registry *reg, const char *id);
bool reg_add(Registry *reg, const Colony *colony);
bool reg_replace(Registry *reg, const Colony *colony);
int reg_count(const Registry *reg);
Colony *reg_at(Registry *reg, int index);

void jrn_init(Journal *journal);
void jrn_record(Journal *journal, const Colony *colony);
bool jrn_undo(Journal *journal, Registry *reg, const char *id, Colony *restored);
int jrn_depth(const Journal *journal);

void ops_init(OpsContext *ctx, Registry *reg, Journal *journal);
Reply ops_found(OpsContext *ctx, const char *id, const char *planet);
Reply ops_build(OpsContext *ctx, const char *id, const char *kind);
Reply ops_advance(OpsContext *ctx, const char *id, int64_t ticks);
Reply ops_demolish(OpsContext *ctx, const char *id, const char *kind);
Reply ops_undo(OpsContext *ctx, const char *id);

int srch_rank(Registry *reg, Colony **out);
int srch_top(Registry *reg, Colony **out, int limit);
int srch_by_score(Registry *reg, Colony **out, int64_t minimum);

Summary met_summarize(const int64_t *scores, int n);
void met_structure_summary(const Colony *colony, char *out, size_t cap);
void met_status_line(const Colony *colony, char *out, size_t cap);
void met_rank_header(Colony **colonies, int n, char *out, size_t cap);
void met_rank_entry(int position, const Colony *colony, char *out, size_t cap);

int main(void);
#endif
