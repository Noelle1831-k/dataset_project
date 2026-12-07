#ifndef BOOKTRACK_COMMON_H
#define BOOKTRACK_COMMON_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <limits.h>
#include <inttypes.h>

#define MAX_PROFILES 128
#define MAX_ENTRIES 1024
#define MAX_JOURNAL 4096
#define MAX_TOKENS 10
#define MAX_KEY 16
#define MAX_VALUE 80
#define MAX_ID 32
#define MAX_TITLE 64
#define MAX_LINE 4096
#define MAX_TEXT 8192

typedef enum {
    ST_OK = 0,
    ST_BAD_ARG,
    ST_NOT_FOUND,
    ST_EMPTY,
    ST_SYNTAX,
    ST_RANGE,
    ST_STATE,
    ST_EXISTS
} StatusCode;

typedef struct {
    char user[MAX_ID];
    char name[MAX_TITLE];
    int64_t goal;
    bool used;
} Profile;

typedef struct {
    char user[MAX_ID];
    char book[MAX_ID];
    char title[MAX_TITLE];
    int64_t total;
    int64_t pages;
    int status;
    bool used;
} Entry;

typedef struct {
    int kind;
    char user[MAX_ID];
    bool has_profile;
    Profile profile;
    bool has_entry;
    Entry entry;
} JournalRecord;

typedef struct {
    Profile profiles[MAX_PROFILES];
    Entry entries[MAX_ENTRIES];
    int nprofiles;
    int nentries;
} Registry;

typedef struct {
    JournalRecord records[MAX_JOURNAL];
    int len;
} Journal;

typedef struct {
    char command[MAX_KEY];
    char keys[MAX_TOKENS][MAX_KEY];
    char vals[MAX_TOKENS][MAX_VALUE];
    int count;
} ParsedLine;

typedef struct {
    int64_t books;
    int64_t read;
    int64_t reading;
    int64_t want;
    int64_t pages;
    int64_t total;
    int64_t pct;
    int64_t goal_pct;
    int64_t mean;
    int64_t median;
    int64_t score;
} UserStats;

typedef struct {
    Profile *profile;
    UserStats stats;
} RankRow;

enum JournalKind {
    JRN_PROFILE = 0,
    JRN_ADD = 1,
    JRN_ENTRY = 2,
    JRN_REMOVE = 3
};

StatusCode lex_parse(const char *raw, ParsedLine *line);
const char *lex_get(const ParsedLine *line, const char *key);
StatusCode lex_int(const char *text, int64_t low, int64_t high, int64_t *value);
int lex_choice_index(const char *text, const char *const *choices, int count);

StatusCode dom_profile(const char *user, const char *name, int64_t goal, Profile *out);
StatusCode dom_entry(const char *user, const char *book, const char *title,
                     int64_t total, int64_t pages, int status, Entry *out);
StatusCode dom_parse_status(const char *text, int *status);
const char *dom_status_name(int status);
int64_t dom_entry_pct(const Entry *entry);

void reg_init(Registry *registry);
Profile *reg_find_profile(Registry *registry, const char *user);
Entry *reg_find_entry(Registry *registry, const char *user, const char *book);
StatusCode reg_put_profile(Registry *registry, const Profile *profile);
StatusCode reg_put_entry(Registry *registry, const Entry *entry);
bool reg_remove_profile(Registry *registry, const char *user);
bool reg_remove_entry(Registry *registry, const char *user, const char *book);

void jrn_init(Journal *journal);
void jrn_record_profile(Journal *journal, const char *user, const Profile *old);
void jrn_record_entry(Journal *journal, int kind, const Entry *old, const Entry *current);
bool jrn_undo(Journal *journal, Registry *registry);

int srch_filter(Registry *registry, const char *user, const int *state,
                int64_t minimum, const char *sort_key, bool descending,
                Entry **out, int capacity);
int srch_leaderboard(Registry *registry, int top, RankRow *out, int capacity,
                     bool *has_more);

void met_user_stats(Registry *registry, const char *user, UserStats *stats);
void met_render_user(char *out, size_t cap, const char *user, const UserStats *stats);
void met_render_row(char *out, size_t cap, const Entry *entry);
void met_render_rank(char *out, size_t cap, int64_t rank, const RankRow *row);

StatusCode ops_execute(Registry *registry, Journal *journal, const ParsedLine *line,
                       char *output, size_t cap);

#endif
