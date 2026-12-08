#ifndef THREATBLOCKER_COMMON_H
#define THREATBLOCKER_COMMON_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define LEX_LINE_MAX 1024
#define LEX_MAX_FIELDS 8
#define LEX_MAX_KEY 32
#define LEX_MAX_VALUE 32
#define ID_MAX_LEN 24
#define REG_MAX_ENTITIES 1024
#define HISTORY_MAX 64
#define REPLY_MAX_LINES 1100
#define REPLY_MAX_LINE 192

typedef enum {
  ST_OK = 0,
  ST_SYNTAX,
  ST_BAD_ARG,
  ST_UNKNOWN_FIELD,
  ST_MISSING_FIELD,
  ST_DUPLICATE,
  ST_NOT_FOUND,
  ST_CONFLICT,
  ST_POLICY,
  ST_NO_HISTORY,
  ST_UNKNOWN_COMMAND
} StatusCode;

typedef enum { SORT_SCORE = 0, SORT_ID, SORT_BYTES } SortMode;

typedef struct {
  char key[LEX_MAX_KEY];
  char value[LEX_MAX_VALUE];
} Field;

typedef struct {
  char id[ID_MAX_LEN + 1];
  char channel[5];
  char status[12];
  int64_t severity;
  int64_t confidence;
  int64_t nbytes;
} Entity;

typedef struct {
  Entity items[REG_MAX_ENTITIES];
  int count;
  int64_t registered;
  int64_t updates;
  int64_t auto_blocks;
} Registry;

typedef struct {
  Entity snapshots[HISTORY_MAX][REG_MAX_ENTITIES];
  int counts[HISTORY_MAX];
  int head;
  int size;
} Journal;

typedef struct {
  Registry registry;
  Journal *journal;
} OperationEngine;

typedef struct {
  int count;
  char lines[REPLY_MAX_LINES][REPLY_MAX_LINE];
} Reply;

typedef struct {
  bool has_channel;
  bool has_status;
  char channel[5];
  char status[12];
  int64_t min_score;
  int64_t max_score;
  SortMode sort;
  int64_t limit;
} SearchSpec;

extern const char *const k_channels[3];
extern const char *const k_statuses[4];
extern const char *const k_modes[3];
extern const char *const k_sorts[3];

StatusCode lex_split(const char *line, char *command, size_t command_cap,
                     Field *fields, int *field_count);
StatusCode lex_int(const char *text, int64_t low, int64_t high, int64_t *out);
StatusCode lex_enum(const char *text, const char *const *allowed, int allowed_count,
                   char *out, size_t cap);
StatusCode lex_id(const char *text, char *out, size_t cap);
const char *lex_error(StatusCode status);

StatusCode dom_make(const char *id, const char *channel, int64_t severity,
                    int64_t confidence, int64_t nbytes, Entity *out);
const char *dom_target(const char *mode);
int64_t dom_floor(const char *status);
void dom_auto(int64_t score, Entity *entity, int *auto_flag);

int64_t dom_score(const Entity *entity);
bool dom_channel_ok(const char *channel);

void reg_init(Registry *reg);
bool reg_has(const Registry *reg, const char *id);
Entity *reg_get(Registry *reg, const char *id);
StatusCode reg_add(Registry *reg, const Entity *entity);
void reg_note_auto(Registry *reg);
void reg_snapshot(const Registry *reg, Entity *rows, int *count);
void reg_restore(Registry *reg, const Entity *rows, int count);

void jrn_init(Journal *journal);
void jrn_record(Journal *journal, const Entity *rows, int count);
int jrn_available(const Journal *journal);
bool jrn_rollback(Journal *journal, int steps, Entity *out, int *out_count);

void ops_init(OperationEngine *engine, Journal *journal);
void ops_handle(OperationEngine *engine, const char *command, const Field *fields,
               int field_count, Reply *reply);

int srch_select(const Entity *items, int count, const SearchSpec *spec,
                Entity **out, int max_out);
void met_report(const Entity *const *rows, int count, const char *scope,
                char *out, size_t cap);

#endif /* THREATBLOCKER_COMMON_H */
