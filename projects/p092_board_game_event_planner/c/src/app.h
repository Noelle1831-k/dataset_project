#ifndef APP_H
#define APP_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define ID_CAP 33
#define TOK_CAP 96
#define TOK_MAX 12
#define LINE_CAP 1024
#define MAX_EVENTS 64
#define MAX_PLAYERS 128
#define MAX_GAMES 128
#define MAX_SESSIONS 64
#define MAX_ATTENDEES 512
#define MAX_HISTORY 64
#define MAX_K 10

typedef struct {
    int argc;
    char argv[TOK_MAX][TOK_CAP];
} Tokens;

typedef struct {
    char id[ID_CAP];
    char title[ID_CAP];
    int date;
    int capacity;
    int minutes;
} Event;

typedef struct {
    char id[ID_CAP];
    char name[ID_CAP];
    int tier;
} Player;

typedef struct {
    char id[ID_CAP];
    char title[ID_CAP];
    int minp;
    int maxp;
    int minutes;
    int complexity;
} Game;

typedef struct {
    char eid[ID_CAP];
    char gid[ID_CAP];
} Session;

typedef struct {
    char eid[ID_CAP];
    char pid[ID_CAP];
    int pref;
} Attendee;

typedef struct {
    Event events[MAX_EVENTS];
    int event_count;
    Player players[MAX_PLAYERS];
    int player_count;
    Game games[MAX_GAMES];
    int game_count;
    Session sessions[MAX_SESSIONS];
    int session_count;
    Attendee attendees[MAX_ATTENDEES];
    int attendee_count;
} State;

typedef struct {
    char label[16];
    State *snap;
} HistoryEntry;

typedef struct {
    HistoryEntry entries[MAX_HISTORY];
    int count;
} History;

void copy_text(char *dst, size_t cap, const char *src);

void tokenize_line(const char *line, Tokens *out);
int parse_int(const char *text, int low, int high, int *out);
int is_name(const char *text);
int date_parts_ok(int value);

void init_state(State *state);
State *snapshot_state(const State *state);
int find_event(const State *state, const char *eid);
int find_player(const State *state, const char *pid);
int find_game(const State *state, const char *gid);
int find_session(const State *state, const char *eid);
int find_attendee(const State *state, const char *eid, const char *pid);
void add_attendee(State *state, const char *eid, const char *pid, int pref);
int remove_attendee(State *state, const char *eid, const char *pid);
int party_size(const State *state, const char *eid);

int cmd_event(State *state, const Tokens *tokens);
int cmd_player(State *state, const Tokens *tokens);
int cmd_game(State *state, const Tokens *tokens);
int cmd_join(State *state, const Tokens *tokens);
int cmd_leave(State *state, const Tokens *tokens);
int cmd_assign(State *state, const Tokens *tokens);

int history_depth(const History *hist);
void history_record(History *hist, const char *label, State *owned_snapshot);
int history_undo(History *hist, State *state);

int cmd_query(State *state, const Tokens *tokens);
void top_event(const State *state, const char **best_id, int *best_count);

int avg_tier_milli(const State *state, const char *eid);
int score_game(const Event *event, const Game *game, int party, int avg_milli);
int cmd_recommend(State *state, const Tokens *tokens);

void tier_spread(const State *state, const char *eid, char *out, size_t cap);
int cmd_stats(const State *state, const History *hist);

#endif
