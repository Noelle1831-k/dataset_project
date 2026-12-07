#ifndef APP_H
#define APP_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_ABS 1000000000
#define MAX_QUESTS 256
#define MAX_HISTORY 64
#define TARGET_MIN 1
#define TARGET_MAX 1000
#define REWARD_MIN 0
#define REWARD_MAX 10000
#define PRIORITY_MIN 1
#define PRIORITY_MAX 100
#define ACT_MAX 1000
#define MAX_TOKENS 32

typedef struct Quest {
    int qid;
    int target;
    int reward;
    int priority;
    int progress;
} Quest;

typedef struct Snapshot {
    Quest *items;
    int count;
} Snapshot;

typedef struct State {
    Quest quests[MAX_QUESTS];
    int count;
    Snapshot history[MAX_HISTORY];
    int history_count;
} State;

typedef struct ViewRequest {
    char mode[16];
    long long value;
    bool has_value;
} ViewRequest;

typedef struct QuestStats {
    int total;
    int active;
    int done;
    int done_reward;
    int pending_reward;
    int avg_pct;
    int best_id;
} QuestStats;

int tokenize(char *line, char **tokens, int max_tokens);
bool parse_int(const char *text, long long *value);
bool numeric_args(char **tokens, int count, long long *values);
bool parse_view(char **tokens, int count, ViewRequest *request);
bool within(long long value, int low, int high);

void init_state(State *state);
void free_state(State *state);
void make_quest(Quest *quest, int qid, int target, int reward, int priority);
int quest_percent(const Quest *quest);
const char *quest_status(const Quest *quest);
int find_index(const State *state, int qid);
Quest *get_quest(State *state, int qid);
const Quest *get_quest_const(const State *state, int qid);
void clamp_progress(Quest *quest);

void history_record(State *state);
bool history_undo(State *state);
void history_clear(State *state);
bool history_available(const State *state);
int history_depth(const State *state);
int latest_snapshot_size(const State *state);

bool valid_fields(long long target, long long reward, long long priority);
void add_quest(State *state, int qid, int target, int reward, int priority,
               char *output, size_t output_size);
void update_quest(State *state, int qid, int target, int reward, int priority,
                  char *output, size_t output_size);
void apply_act(State *state, int qid, int amount, char *output, size_t output_size);
void remove_quest(State *state, int qid, char *output, size_t output_size);

void progress_bar(char *output, size_t output_size, int percent);
void format_quest(const Quest *quest, char *output, size_t output_size);
bool quest_matches(const Quest *quest, const char *mode);
int select_quests(const State *state, const char *mode, Quest *out, int max_out);
void render_one(const State *state, int qid, char *output, size_t output_size);

int quest_rank_compare(const void *left, const void *right);
int ordered_quests(const State *state, Quest *out, int max_out);
const Quest *best_quest(const State *state);
int top_quests(const State *state, int limit, Quest *out, int max_out);
void format_rank_line(int place, const Quest *quest, char *output, size_t output_size);

void collect_stats(const State *state, QuestStats *stats);
void format_stats(const State *state, char *output, size_t output_size);

#endif
