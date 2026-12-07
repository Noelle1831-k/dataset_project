#ifndef APP_H
#define APP_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_MEETINGS 64
#define MAX_ATTENDEES 16
#define MAX_NOTES 24
#define MAX_HISTORY 64
#define MAX_TOKENS 16
#define DATE_MAX 99999999LL

typedef struct Attendee {
    char name[32];
    char role[32];
    int weight;
} Attendee;

typedef struct Note {
    char topic[32];
    int minutes;
    int duration;
} Note;

typedef struct Meeting {
    char id[32];
    int date;
    char title[65];
    int closed;
    int attendee_count;
    Attendee attendees[MAX_ATTENDEES];
    int note_count;
    Note notes[MAX_NOTES];
} Meeting;

typedef struct Catalog {
    Meeting meetings[MAX_MEETINGS];
    int count;
} Catalog;

typedef struct History {
    Catalog snapshots[MAX_HISTORY];
    int depth;
} History;

typedef struct App {
    Catalog catalog;
    History history;
} App;

typedef struct MutationResult {
    char err[16];
    int created;
    int count;
    long long score;
} MutationResult;

typedef struct MeetingRow {
    char id[32];
    int date;
    char status[8];
    int attendees;
    int notes;
    int minutes;
    int duration;
    long long score;
} MeetingRow;

typedef struct RankRow {
    char id[32];
    int date;
    long long score;
} RankRow;

typedef struct Stats {
    int count;
    int closed;
    int attendees;
    int notes;
    int minutes;
    long long mean_score;
} Stats;

int split_line(char *line, char **tokens, int max_tokens);
int parse_integer(const char *token, long long *value);
const char *check_range(long long value, long long low, long long high);
int valid_id(const char *token);
int valid_word(const char *token);
int valid_title(const char *token);
int valid_scope(const char *token);

void catalog_init(Catalog *catalog);
Meeting *find_meeting(Catalog *catalog, const char *meeting_id);
Meeting *create_meeting(Catalog *catalog, const char *meeting_id, int date, const char *title);
long long attendee_total(const Meeting *meeting);
void note_totals(const Meeting *meeting, long long *minutes, long long *duration);
const char *status_text(const Meeting *meeting);

void history_init(History *history);
void history_record(History *history, const Catalog *catalog);
int history_undo(History *history, Catalog *restored);
int history_depth(const History *history);

void set_meeting(Catalog *catalog, const char *meeting_id, int date, const char *title, MutationResult *result);
void join_meeting(Catalog *catalog, const char *meeting_id, const char *name, const char *role, int weight, MutationResult *result);
void add_note(Catalog *catalog, const char *meeting_id, const char *topic, int minutes, int duration, MutationResult *result);
void close_meeting(Catalog *catalog, const char *meeting_id, MutationResult *result);

int list_meetings(const Catalog *catalog, const char *scope, MeetingRow *rows, int max_rows);
int filter_dates(const Catalog *catalog, int date_from, int date_to, int *indices, int max_indices);

long long meeting_score(const Meeting *meeting);
int rank_rows(const Catalog *catalog, RankRow *rows, int max_rows);
int top_meetings(const Catalog *catalog, int limit, RankRow *rows, int max_rows);

Stats compute_stats(const Catalog *catalog, int date_from, int date_to);

#endif
