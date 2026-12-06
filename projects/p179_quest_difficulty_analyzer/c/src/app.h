#ifndef QUEST_APP_H
#define QUEST_APP_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <limits.h>

#define MAX_QUESTS 256
#define MAX_HISTORY 256
#define TOKEN_LEN 64
#define TOKEN_MAX 10
#define LINE_LEN 512
#define OUT_LEN 160
#define REPORT_LEN 128

#define ERR_UNKNOWN "UNKNOWN_CMD"
#define ERR_ARGS "ARG_COUNT"
#define ERR_ID "BAD_ID"
#define ERR_NUM "BAD_NUM"
#define ERR_RANGE "BAD_RANGE"
#define ERR_DUP "DUP_ID"
#define ERR_MISS "NOT_FOUND"
#define ERR_HISTORY "EMPTY_HISTORY"
#define ERR_GRADE "BAD_GRADE"
#define ERR_K "BAD_K"
#define ERR_FULL "FULL"
#define STATUS_OK "OK"

typedef struct {
    char qid[32];
    int enemy;
    int skill;
    int time;
} Quest;

typedef struct {
    Quest items[MAX_QUESTS];
    int count;
} Roster;

typedef struct {
    char action[16];
    Quest quest;
} HistoryEntry;

typedef struct {
    HistoryEntry entries[MAX_HISTORY];
    int count;
} UndoStack;

int split_line(const char *line, char tokens[][TOKEN_LEN], int max_tokens);
int valid_id(const char *text);
int parse_int(const char *token, int *value);
int parse_params(char tokens[][TOKEN_LEN], int start, int count,
                 int *enemy, int *skill, int *time);
int in_param_range(int enemy, int skill, int time);
int valid_grade(const char *token);
int positive_k(const char *token, int *value);

int quest_score(const Quest *quest);
char quest_grade(int score);
int valid_values(int enemy, int skill, int time);
int roster_find(const Roster *roster, const char *qid);
void roster_insert(Roster *roster, const Quest *quest);
int roster_erase(Roster *roster, const char *qid);

void history_record(UndoStack *undo, const char *action, const Quest *quest);
int history_revert(UndoStack *undo, Roster *roster, char action[16], char qid[32]);

const char *add_quest(Roster *roster, UndoStack *undo, const char *qid,
                      int enemy, int skill, int time, Quest *created);
const char *update_quest(Roster *roster, UndoStack *undo, const char *qid,
                         int enemy, int skill, int time, Quest *changed);
const char *delete_quest(Roster *roster, UndoStack *undo, const char *qid);

int rate_quest(const Roster *roster, const char *qid, char out[OUT_LEN]);
int grade_matches(const Quest *quest, const char *grade);
int filtered_quests(const Roster *roster, const char *grade,
                    Quest out[MAX_QUESTS]);

int rank_compare(const void *left, const void *right);
int ranked_quests(const Roster *roster, int width, const char *grade,
                  Quest out[MAX_QUESTS]);
int top_report(const Roster *roster, int width, const char *grade,
               char lines[][REPORT_LEN], int max_lines);

void stats_line(const Roster *roster, char out[OUT_LEN]);

#endif
