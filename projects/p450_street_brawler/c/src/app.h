#ifndef APP_H
#define APP_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ENTITIES 48
#define JOURNAL_LIMIT 1024
#define ENERGY_CAP 120
#define TOKEN_MAX 32
#define LINE_MAX_LEN 192
#define MAX_TOKENS 8

typedef struct {
    int slot;
    char ident[20];
    char name[20];
    int max_hp;
    int hp;
    int atk;
    int tier;
    int guard;
    bool used;
    bool alive;
} Entity;

typedef struct {
    int kind;
    int slot;
    int hp;
    int guard;
    bool alive;
    bool used;
    int score;
    int energy;
    int damage;
    int hits;
    int defeated;
} JournalEntry;

typedef struct {
    bool initialized;
    int level;
    int max_hp;
    int energy;
    int score;
    int damage;
    int hits;
    int defeated;
    Entity entities[MAX_ENTITIES];
    int entity_count;
    JournalEntry journal[JOURNAL_LIMIT];
    int journal_count;
} World;

/* parser.c */
int tokenize_line(const char *line, char tokens[][TOKEN_MAX], int max_tokens);
bool parse_int(const char *text, int *out);
bool is_identifier(const char *text);
bool is_name(const char *text);
bool expect_tokens(int count, int minimum, int maximum);

/* store.c */
void world_init(World *world);
void world_reset(World *world, int level, int max_hp, int energy);
int free_slot(World *world);
Entity *find_entity(World *world, const char *ident);
Entity *add_entity(World *world, const char *ident, const char *name,
                   int hp, int atk, int tier);
int alive_entities(World *world, Entity **out, int capacity);
int threat_of(const Entity *entity);

/* history.c */
void record(World *world, int kind, int slot);
void restore(World *world, const JournalEntry *entry);
int undo(World *world, int count);
int depth(const World *world);

/* mutations.c */
bool spawn(World *world, const char *ident, const char *name, int hp, int atk, int tier,
           char *error, char *line);
bool strike(World *world, const char *ident, int combo, char *error, char *line);
bool guard_move(World *world, const char *ident, int shield, char *error, char *line);
bool special(World *world, const char *ident, const char *kind, char *error, char *line);

/* query.c */
int run_query(World *world, const char *mode, const char *text_arg, int int_arg,
              char lines[][LINE_MAX_LEN], int capacity);

/* ranking.c */
int order_entities(World *world, Entity **out, int capacity);
int rank(World *world, int k, char lines[][LINE_MAX_LEN], int capacity);
Entity *top_entity(World *world);

/* analytics.c */
int total_hp(World *world);
int average_hp(World *world);
int build_stats(World *world, char lines[][LINE_MAX_LEN], int capacity);

/* main.c */
int dispatch(World *world, char tokens[][TOKEN_MAX], int count, char lines[][LINE_MAX_LEN]);
int main(void);

#endif
