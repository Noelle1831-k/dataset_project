#ifndef APP_H
#define APP_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SITES 200
#define MAX_TRIPS 100
#define MAX_VISITS 120
#define HISTORY_LIMIT 512
#define TOKEN_MAX 40
#define TOKEN_COUNT 12
#define ID_MAX 17
#define COUNTRY_MAX 13
#define KIND_MAX 12
#define LINE_MAX 1024
#define OUT_MAX 16384

typedef struct {
    char id[ID_MAX];
    char country[COUNTRY_MAX];
    char kind[KIND_MAX];
    int rating;
    int fee;
    int duration;
} Site;

typedef struct {
    char site[ID_MAX];
    int day;
} Visit;

typedef struct {
    char id[ID_MAX];
    char country[COUNTRY_MAX];
    int start;
    int days;
    int budget;
    Visit visits[MAX_VISITS];
    int visit_count;
} Trip;

typedef struct {
    char action[16];
    char site[ID_MAX];
    char trip[ID_MAX];
    int day;
    int old_rating;
} HistoryEntry;

typedef struct {
    Site sites[MAX_SITES];
    int site_count;
    Trip trips[MAX_TRIPS];
    int trip_count;
    HistoryEntry history[HISTORY_LIMIT];
    int history_count;
} State;

typedef struct {
    char tokens[TOKEN_COUNT][TOKEN_MAX];
    int count;
} Tokens;

typedef struct {
    char data[OUT_MAX];
    size_t len;
} Buffer;

void copy_text(char *dst, size_t cap, const char *src);
Tokens tokenize(const char *line);
bool parse_int(const char *text, int low, int high, int *out);
bool valid_id(const char *text);
bool valid_country(const char *text);
bool valid_kind(const char *text);

void buf_init(Buffer *buffer);
void buf_add(Buffer *buffer, const char *text);
void buf_add_int(Buffer *buffer, int value);

void state_init(State *state);
Site *find_site(State *state, const char *id);
Trip *find_trip(State *state, const char *id);
void add_site(State *state, const Site *site);
void add_trip(State *state, const Trip *trip);
void drop_site(State *state, const char *id);
void drop_trip(State *state, const char *id);
int find_visit(const Trip *trip, const char *site_id);
int visit_count(const Trip *trip);
int day_load(State *state, const Trip *trip, int day);
int spent(State *state, const Trip *trip);
void record(State *state, const HistoryEntry *entry);
bool pop_record(State *state, HistoryEntry *out);

void cmd_add_site(State *state, const Tokens *args, Buffer *out);
void cmd_add_trip(State *state, const Tokens *args, Buffer *out);
void cmd_plan(State *state, const Tokens *args, Buffer *out);
void cmd_unplan(State *state, const Tokens *args, Buffer *out);
void cmd_rate(State *state, const Tokens *args, Buffer *out);
void cmd_undo(State *state, Buffer *out);
void cmd_query(State *state, const Tokens *args, Buffer *out);
void cmd_find(State *state, const Tokens *args, Buffer *out);
int site_value(const Site *site);
void cmd_top(State *state, const Tokens *args, Buffer *out);
void cmd_stats(State *state, const Tokens *args, Buffer *out);

#endif
