#ifndef SHOPPING_COMMON_H
#define SHOPPING_COMMON_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define LEX_MAX_FIELDS 6
#define LEX_KEY_MAX 12
#define LEX_VALUE_MAX 47
#define LEX_COMMAND_MAX 12

typedef enum {
    ST_OK = 0,
    ST_SYNTAX,
    ST_BAD_ARG,
    ST_DUP,
    ST_NOT_FOUND,
    ST_EMPTY,
    ST_COMMAND,
    ST_INTERNAL
} StatusCode;

typedef struct {
    char key[LEX_KEY_MAX + 1];
    char value[LEX_VALUE_MAX + 1];
} Field;

typedef struct {
    Field items[LEX_MAX_FIELDS];
    int count;
} Fields;

typedef struct {
    char command[LEX_COMMAND_MAX + 1];
    Fields fields;
    bool empty;
} Lexed;

typedef struct {
    char id[17];
    char name[21];
    char cat[17];
    int64_t qty;
    int64_t cents;
    int64_t priority;
} Item;

typedef struct {
    Item *rows;
    size_t count;
    size_t capacity;
} Registry;

typedef struct {
    Item *items;
    size_t count;
} Snapshot;

typedef struct {
    Snapshot *frames;
    size_t count;
    size_t capacity;
} Journal;

typedef struct {
    Item *items;
    size_t count;
} ItemList;

typedef struct {
    Item *selected;
    size_t count;
    int64_t spend;
    int64_t value;
} PlanResult;

typedef struct {
    char *data;
    size_t length;
    size_t capacity;
} TextBuffer;

const char *status_text(StatusCode status);

StatusCode lex_line(const char *line, Lexed *out);
int lex_has(const Fields *fields, const char *key);
StatusCode lex_int(const Fields *fields, const char *key, int64_t fallback,
                   int64_t *out);
StatusCode lex_field(const Fields *fields, const char *key, const char **out);
StatusCode lex_allowed(const Fields *fields, const char *const *names, int count);

StatusCode dom_build(const Fields *fields, Item *out);
StatusCode dom_update(const Item *current, const Fields *fields, Item *out);
StatusCode dom_require_id(const Fields *fields, const char **out);

void reg_init(Registry *registry);
void reg_free(Registry *registry);
int reg_find(const Registry *registry, const char *id);
size_t reg_size(const Registry *registry);
StatusCode reg_add(Registry *registry, const Item *item);
StatusCode reg_put(Registry *registry, const Item *item);
StatusCode reg_remove(Registry *registry, const char *id);
StatusCode reg_restore(Registry *registry, const Item *items, size_t count);
Item *reg_list(const Registry *registry, size_t *count);
void reg_free_list(Item *items);

void jrn_init(Journal *journal);
void jrn_free(Journal *journal);
size_t jrn_size(const Journal *journal);
StatusCode jrn_record(Journal *journal, const Registry *registry);
StatusCode jrn_rollback(Journal *journal, Registry *registry, int64_t steps,
                        int *applied);

StatusCode ops_add(Registry *registry, Journal *journal, const Fields *fields,
                   TextBuffer *out);
StatusCode ops_update(Registry *registry, Journal *journal, const Fields *fields,
                      TextBuffer *out);
StatusCode ops_remove(Registry *registry, Journal *journal, const Fields *fields,
                      TextBuffer *out);
StatusCode ops_plan(Registry *registry, const Fields *fields, TextBuffer *out);
StatusCode ops_filter(Registry *registry, const Fields *fields, TextBuffer *out);
StatusCode ops_report(Registry *registry, TextBuffer *out);
StatusCode ops_rollback(Registry *registry, Journal *journal, const Fields *fields,
                        TextBuffer *out);

void met_buf_init(TextBuffer *buffer);
void met_buf_reset(TextBuffer *buffer);
void met_buf_free(TextBuffer *buffer);
int met_emit(TextBuffer *buffer, const char *text);
int met_emitf(TextBuffer *buffer, const char *format, ...);
void met_filter(TextBuffer *buffer, const ItemList *list);
void met_report(TextBuffer *buffer, const Registry *registry);

StatusCode srch_filter(const Registry *registry, const char *cat, int64_t low,
                       int64_t high, ItemList *out);
StatusCode srch_plan(const Registry *registry, int64_t budget, PlanResult *out);
void srch_free_list(ItemList *list);
void srch_free_plan(PlanResult *plan);
void srch_top_ids(const Registry *registry, size_t limit, char *out, size_t cap);

#endif
