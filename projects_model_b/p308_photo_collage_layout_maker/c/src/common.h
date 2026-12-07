#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#ifndef COLLAGE_COMMON_H
#define COLLAGE_COMMON_H

#define MAX_ID 25
#define MAX_NAME 25
#define MAX_EFFECT 12
#define MAX_FIELDS 16
#define MAX_KEY 24
#define MAX_VALUE 48
#define MAX_TOKENS 24
#define MAX_SNAPSHOTS 256

typedef enum {
    ST_OK = 0,
    ST_BAD_ARG,
    ST_NOT_FOUND,
    ST_EMPTY,
    ST_EXISTS,
    ST_FULL,
    ST_RANGE,
    ST_SYNTAX
} StatusCode;

typedef struct {
    bool blank;
    char name[16];
    int field_count;
    char keys[MAX_FIELDS][MAX_KEY];
    char values[MAX_FIELDS][MAX_VALUE];
} Command;

typedef struct {
    char id[MAX_ID];
    char name[MAX_NAME];
    int64_t canvas_w;
    int64_t canvas_h;
    int64_t capacity;
} Template;

typedef struct {
    char id[MAX_ID];
    char template_id[MAX_ID];
    int64_t slot;
    int64_t x;
    int64_t y;
    int64_t w;
    int64_t h;
    int64_t border;
    char effect[MAX_EFFECT];
} Photo;

typedef struct {
    Template *templates;
    size_t template_count;
    size_t template_cap;
    Photo *photos;
    size_t photo_count;
    size_t photo_cap;
} Registry;

typedef struct {
    Registry *items;
    size_t count;
    size_t capacity;
} Journal;

typedef struct {
    Registry registry;
    Journal journal;
} OperationEngine;

const char *lex_status_name(StatusCode status);
StatusCode lex_parse_line(const char *line, Command *command);
StatusCode lex_int(const char *raw, int64_t low, int64_t high, int64_t *out);
StatusCode lex_ident(const char *raw);
StatusCode lex_pair(const char *raw, int64_t low, int64_t high,
                    int64_t *first, int64_t *second);
StatusCode lex_require(const Command *command, const char *required,
                       const char *optional);
const char *lex_get(const Command *command, const char *key);
bool lex_has(const Command *command, const char *key);

bool dom_effect_valid(const char *effect);
int64_t dom_photo_area(const Photo *photo);
int64_t dom_canvas_area(const Template *layout);
void dom_frame_text(const Photo *photo, char *out, size_t cap);
StatusCode dom_make_template(const Command *command, Template *layout);
StatusCode dom_make_photo(const Command *command, const Template *layout,
                          Photo *photo);
StatusCode dom_adjust_photo(const Photo *source, const Command *command,
                            Photo *out);
StatusCode dom_style_photo(const Photo *source, const Command *command,
                           Photo *out);
StatusCode dom_check_frame(int64_t x, int64_t y, int64_t w, int64_t h,
                           int64_t canvas_w, int64_t canvas_h);

void reg_init(Registry *registry);
void reg_free(Registry *registry);
bool reg_clone(const Registry *source, Registry *target);
Template *reg_get_template(const Registry *registry, const char *id);
Photo *reg_get_photo(const Registry *registry, const char *id);
bool reg_slot_used(const Registry *registry, const char *template_id,
                   int64_t slot);
StatusCode reg_add_template(Registry *registry, const Template *layout);
StatusCode reg_add_photo(Registry *registry, const Photo *photo);
StatusCode reg_replace_photo(Registry *registry, const Photo *photo);

void jrn_init(Journal *journal);
void jrn_free(Journal *journal);
bool jrn_record(Journal *journal, const Registry *registry);
int64_t jrn_remaining(const Journal *journal);
StatusCode jrn_rollback(Journal *journal, Registry *registry,
                        int64_t steps, int64_t *actual);

void ops_init(OperationEngine *engine);
void ops_free(OperationEngine *engine);
StatusCode ops_apply(OperationEngine *engine, const Command *command,
                     char *output, size_t cap);

StatusCode srch_select(const Registry *registry, const Command *command,
                       Photo **selected, size_t *count);
StatusCode srch_render(const Photo *photo, char *output, size_t cap);

StatusCode met_render_report(const Registry *registry, const Template *layout,
                             char *output, size_t cap);

#endif
