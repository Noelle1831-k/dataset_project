#ifndef RSVP_COMMON_H
#define RSVP_COMMON_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define MAX_ID 16
#define MAX_EVENTS 64
#define MAX_GUESTS 128
#define MAX_TOKENS 32
#define MAX_JOURNAL 4096
#define ID_SIZE 17

typedef enum { ST_OK = 0, ST_BAD_ARG, ST_NOT_FOUND, ST_EMPTY, ST_EXISTS, ST_FULL }
StatusCode;

typedef struct {
    char guest[ID_SIZE];
    int status;
} Reservation;

typedef struct {
    char id[ID_SIZE];
    int64_t capacity;
    int seq;
    int n;
    Reservation guests[MAX_GUESTS];
} Event;

typedef struct {
    Event events[MAX_EVENTS];
    int n;
    int seq;
} Registry;

typedef struct {
    char event_id[ID_SIZE];
    bool had_event;
    Event snapshot;
} JournalEntry;

typedef struct {
    JournalEntry *items;
    int n;
    int cap;
} Journal;

typedef struct {
    char key[32];
    char value[80];
} Pair;

typedef struct {
    Pair items[16];
    int n;
} Pairs;

typedef struct {
    char *items[MAX_TOKENS];
    int n;
} Tokens;

typedef struct {
    char id[ID_SIZE];
    int64_t yes;
    int64_t fill_bp;
} LeaderRow;

void dom_make_event(Event *event, const char *id, int64_t capacity, int seq);
int dom_find_guest(const Event *event, const char *guest);
int64_t dom_yes_count(const Event *event);
int64_t dom_rate_bp(int64_t numerator, int64_t denominator);
bool dom_confirmed_full(const Event *event);
const char *dom_status_name(int status);

int lex_tokenize(char *line, Tokens *tokens);
int lex_parse_pairs(const Tokens *tokens, Pairs *pairs);
int lex_parse_int(const char *text, int64_t lower, int64_t upper, int64_t *out);
bool lex_valid_id(const char *text);
bool lex_valid_status(const char *text);
bool lex_require_keys(const Pairs *pairs, const char *const *keys, int count);
const char *lex_value(const Pairs *pairs, const char *key);

void reg_init(Registry *registry);
Event *reg_find(Registry *registry, const char *id);
StatusCode reg_create(Registry *registry, const char *id, int64_t capacity);
void reg_put(Registry *registry, const Event *event);
bool reg_remove(Registry *registry, const char *id);

StatusCode ops_create(Registry *registry, const char *id, int64_t capacity);
StatusCode ops_rsvp(Registry *registry, const char *id, const char *guest,
                    const char *status, Event *snapshot, bool *has_snapshot);
StatusCode ops_cancel(Registry *registry, const char *id, const char *guest,
                      Event *snapshot, bool *has_snapshot);

bool jrn_init(Journal *journal);
void jrn_free(Journal *journal);
bool jrn_record(Journal *journal, const char *id, const Event *snapshot, bool had_event);
void jrn_discard(Journal *journal, const char *id);
StatusCode jrn_rollback(Registry *registry, Journal *journal, const char *id,
                        int steps, int *restored);

StatusCode srch_filter(Registry *registry, const char *id, const char *status,
                       char names[][ID_SIZE], int *count);
void srch_leaderboard(Registry *registry, LeaderRow *rows, int *count);

void met_format_report(const Event *event, char *buffer, size_t capacity);
void met_format_rank(int position, const LeaderRow *row, char *buffer, size_t capacity);

#endif
