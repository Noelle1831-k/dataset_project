#ifndef APP_H
#define APP_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ROOMS 1000
#define MAX_HISTORY 1024
#define MAX_ID 32
#define MAX_TOKEN 64
#define MAX_TOKENS 10

enum {
    STATUS_UNEXPLORED = 0,
    STATUS_CLEARED = 1,
    STATUS_FAILED = 2
};

enum {
    ACTION_ADD = 0,
    ACTION_UPDATE = 1,
    ACTION_REMOVE = 2,
    ACTION_DELVE = 3
};

typedef struct {
    char id[MAX_ID + 1];
    int depth;
    int threat;
    int reward;
    int status;
} Room;

typedef struct {
    int kind;
    char id[MAX_ID + 1];
    int threat;
    int reward;
    int status;
    int gold;
    int hp;
    int dead;
    Room room;
} Action;

typedef struct {
    bool ready;
    int gold;
    int hp;
    int capacity;
    bool dead;
    int room_count;
    int history_count;
    Room rooms[MAX_ROOMS];
    Action history[MAX_HISTORY];
} Game;

int tokenize_line(const char *line, char tokens[][MAX_TOKEN], int max_tokens);
int parse_int(const char *text, long long *value);
int is_identifier(const char *text);
int in_range(long long value, long long low, long long high);
int valid_status(const char *text);
const char *status_name(int status);
void copy_id(char *destination, const char *source);
void ascii_lower(char *text);

void reset_game(Game *game, int gold, int hp, int capacity);
Room *find_room(Game *game, const char *id);
int insert_room(Game *game, const Room *room);
int remove_room(Game *game, const char *id, Room *removed);
int count_status(const Game *game, int status);

int can_record(const Game *game);
void record_add(Game *game, const char *id);
void record_update(Game *game, const Room *room);
void record_remove(Game *game, const Room *room);
void record_delve(Game *game, const Room *room, int gold, int hp, bool dead);
void undo(Game *game);

void add_room(Game *game, const char *id, int depth, int threat, int reward);
void update_room(Game *game, const char *id, int threat, int reward);
void remove_room_command(Game *game, const char *id);
void delve(Game *game, const char *id, long long power);

void query_rooms(Game *game, char args[][MAX_TOKEN], int argc);
void rank_rooms(Game *game, int limit);
void build_stats(Game *game);

#endif
