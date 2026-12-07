#ifndef CULTURE_COMMON_H
#define CULTURE_COMMON_H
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

#define ID_CAP 33
#define TITLE_CAP 128
#define CULTURE_CAP 64
#define MEDIUM_CAP 16
#define MAX_TOKENS 16

typedef enum {
    ST_OK = 0, ST_BAD_ARG, ST_DUP, ST_NOT_FOUND, ST_EMPTY, ST_SYNTAX
} StatusCode;

typedef struct {
    char id[ID_CAP];
    char title[TITLE_CAP];
    char medium[MEDIUM_CAP];
    char culture[CULTURE_CAP];
    int64_t year;
    int64_t score;
} DomItem;

typedef struct {
    DomItem *data;
    int count;
    int capacity;
} Registry;

typedef struct {
    DomItem *image;
    int count;
} Snapshot;

typedef struct {
    Snapshot *shots;
    int depth;
    int capacity;
} Journal;

int lex_tokenize(char *line, char **tokens, int max_tokens);
void lex_canonical(char *token);
bool lex_is_stop(const char *command);
bool lex_valid_id(const char *token);
bool lex_parse_i64(const char *token, int64_t low, int64_t high, int64_t *out);
bool lex_arity(char **tokens, int count, int expected);
const char *lex_status_text(StatusCode status);

bool dom_medium_ok(const char *value);
bool dom_parse_entity(char **args, int count, DomItem *out);
void dom_format_item(const DomItem *item, char *buffer, size_t size);

void reg_init(Registry *registry);
void reg_free(Registry *registry);
bool reg_add(Registry *registry, const DomItem *item);
DomItem *reg_get(Registry *registry, const char *id);
bool reg_remove(Registry *registry, const char *id);
int reg_copy_image(Registry *registry, DomItem **image);
void reg_load(Registry *registry, DomItem *image, int count);
int reg_culture_count(const Registry *registry);
int reg_collect(const Registry *registry, DomItem **out);

void jrn_init(Journal *journal);
void jrn_free(Journal *journal);
bool jrn_record(Journal *journal, Registry *registry);
bool jrn_undo(Journal *journal, Registry *registry, int64_t count);

StatusCode ops_register(Registry *registry, Journal *journal, char **args, int count);
StatusCode ops_update(Registry *registry, Journal *journal, char **args, int count);
StatusCode ops_remove(Registry *registry, Journal *journal, char **args, int count);
StatusCode ops_rollback(Registry *registry, Journal *journal, char **args, int count);

void srch_filter(Registry *registry, char **args, int count);
void srch_leaderboard(Registry *registry, char **args, int count);

void met_report(const Registry *registry);
void met_inspect(Registry *registry, char **args, int count);
#endif
