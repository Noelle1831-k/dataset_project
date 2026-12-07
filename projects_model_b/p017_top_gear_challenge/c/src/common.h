#ifndef ENGINE_COMMON_H
#define ENGINE_COMMON_H

#include <ctype.h>
#include <inttypes.h>
#include <limits.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CARS 64
#define MAX_TOKENS 17
#define MAX_FIELDS 16
#define TOKEN_LEN 96
#define KEY_LEN 16
#define VALUE_LEN 64
#define ID_LEN 17
#define NAME_LEN 17
#define TRACK_LEN 25
#define STATUS_LEN 16
#define MAX_JOURNAL 512
#define MAX_UNDO 100
#define MAX_LINE 4096

typedef enum {
    ST_OK = 0,
    ST_BAD_ARG,
    ST_NOT_FOUND,
    ST_EMPTY,
    ST_SYNTAX,
    ST_RANGE,
    ST_STATE,
    ST_DUP,
    ST_FUEL,
    ST_WORN,
    ST_UNKNOWN
} StatusCode;

typedef struct {
    char key[KEY_LEN];
    char value[VALUE_LEN];
} Field;

typedef struct {
    Field items[MAX_FIELDS];
    int count;
} FieldMap;

typedef struct {
    char cid[ID_LEN];
    char name[NAME_LEN];
    int64_t speed;
    int64_t grip;
    int64_t cap;
    int64_t dist;
    int64_t ticks;
    int64_t fuel;
    int64_t wear;
    int64_t bonus;
    int64_t moves;
    char status[STATUS_LEN];
} Car;

typedef struct {
    char cid[ID_LEN];
    int64_t dist;
    int64_t ticks;
    int64_t fuel;
    int64_t wear;
    int64_t bonus;
    int64_t moves;
    char status[STATUS_LEN];
} Snapshot;

typedef struct {
    char track[TRACK_LEN];
    int64_t laps;
    int64_t limit;
    int64_t moves;
    int64_t undos;
    bool active;
} Session;

typedef struct {
    Session session;
    Car cars[MAX_CARS];
    int count;
} Registry;

typedef struct {
    Snapshot entries[MAX_JOURNAL];
    int size;
} Journal;

typedef struct {
    int64_t mult;
    int64_t fuel_num;
    int64_t wear_div;
    int64_t bonus;
    int64_t lat;
} ModeRule;

extern const char *const STATUS_RUNNING;
extern const char *const STATUS_FINISHED;
extern const char *const STATUS_TIMEOUT;
extern const char *const STATUS_OUT_OF_FUEL;
extern const char *const STATUS_WORN;

const char *lex_status_name(StatusCode code);

StatusCode lex_tokenize(const char *line, char (*tokens)[TOKEN_LEN], int *out_count);
StatusCode lex_command(char (*tokens)[TOKEN_LEN], int count, char *out, size_t cap);
StatusCode lex_fields(char (*tokens)[TOKEN_LEN], int count, FieldMap *map);
StatusCode lex_reject_unknown(const FieldMap *map, const char *const *allowed,
                              int allowed_count);
StatusCode lex_require(const FieldMap *map, const char *const *keys, int key_count);
const char *lex_field(const FieldMap *map, const char *key);
StatusCode lex_decode_int(const FieldMap *map, const char *key, int64_t low,
                         int64_t high, int64_t *out);
StatusCode lex_decode_int_or(const FieldMap *map, const char *key, int64_t low,
                            int64_t high, int64_t fallback, int64_t *out);
StatusCode lex_decode_word(const FieldMap *map, const char *key, size_t low,
                          size_t high, char *out, size_t cap);
StatusCode lex_decode_word_or(const FieldMap *map, const char *key, size_t low,
                             size_t high, const char *fallback, char *out, size_t cap);
StatusCode lex_decode_id(const FieldMap *map, const char *key, size_t low, size_t high,
                        char *out, size_t cap);
StatusCode lex_decode_choice(const FieldMap *map, const char *key,
                            const char *const *allowed, int allowed_count,
                            const char *fallback, char *out, size_t cap);

void dom_car_init(Car *car, const char *cid, const char *name, int64_t speed,
                  int64_t grip, int64_t fuel);
bool dom_car_active(const Car *car);
Snapshot dom_snapshot(const Car *car);
void dom_restore(Car *car, const Snapshot *snap);
void dom_session_init(Session *session, const char *track, int64_t laps, int64_t limit);
int64_t dom_target_distance(const Session *session);
ModeRule dom_mode(const char *mode);
const char *const *dom_mode_names(int *count);
bool dom_valid_car(const Car *car);

void reg_init(Registry *reg);
void reg_reset(Registry *reg, const char *track, int64_t laps, int64_t limit);
bool reg_has_session(const Registry *reg);
int reg_add(Registry *reg, const Car *car);
Car *reg_find(Registry *reg, const char *cid);
int reg_count(const Registry *reg);
int reg_collect(Registry *reg, Car **out, int cap);
int reg_collect_moved(Registry *reg, Car **out, int cap);
int64_t reg_total_moves(const Registry *reg);
int reg_count_status(const Registry *reg, const char *status);

void jrn_init(Journal *journal);
void jrn_clear(Journal *journal);
void jrn_push(Journal *journal, const Snapshot *snap);
int jrn_size(const Journal *journal);
bool jrn_take_back(Journal *journal, int64_t count, Snapshot *out, int cap,
                   int *out_count);

int64_t met_score(const Car *car, const Session *session);
int64_t met_median(const int64_t *values, int count);
int64_t met_percentile(const int64_t *values, int count, int64_t percent);
void met_car_line(const Car *car);
void met_row_line(int64_t position, const Car *car, int64_t score);
void met_state(Registry *registry);

StatusCode ops_init(Registry *reg, Journal *journal, const FieldMap *fields);
StatusCode ops_register(Registry *reg, const FieldMap *fields);
StatusCode ops_move(Registry *reg, Journal *journal, const FieldMap *fields);
StatusCode ops_undo(Registry *reg, Journal *journal, const FieldMap *fields);
StatusCode ops_score(Registry *reg, const FieldMap *fields);
StatusCode ops_state(Registry *reg, const FieldMap *fields);

StatusCode srch_leaderboard(Registry *reg, const FieldMap *fields);

#endif
