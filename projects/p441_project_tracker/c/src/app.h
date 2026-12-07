#ifndef APP_H
#define APP_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define TASK_CAP 8192
#define PROJECT_CAP 2048
#define HIST_CAP 8192
#define FIELD_MAX 16
#define STATUS_MAX 8

typedef struct {
  char id[FIELD_MAX];
  char project[FIELD_MAX];
  int pri;
  int est;
  int act;
  int revs;
  char status[STATUS_MAX];
  char assignee[FIELD_MAX];
} Task;

typedef struct {
  char kind[8];
  char id[FIELD_MAX];
  bool has_snap;
  Task snap;
} UndoEntry;

typedef struct {
  long long n;
  long long done;
  long long open;
  long long est;
  long long act;
  long long avgpri;
  long long medest;
  long long over;
  long long effbp;
} Stats;

extern Task g_tasks[TASK_CAP];
extern int g_task_count;
extern char g_projects[PROJECT_CAP][FIELD_MAX];
extern int g_project_count;
extern UndoEntry g_hist[HIST_CAP];
extern int g_hist_count;

int split_line(char *line, char **toks, int max_toks);
bool valid_name(const char *tok, int maxlen);
bool valid_id(const char *tok);
bool valid_project(const char *tok);
bool valid_assignee(const char *tok);
bool valid_status(const char *tok);
bool parse_int_strict(const char *tok, long long *out);
bool parse_range(const char *tok, int lo, int hi, int *out);
int status_index(const char *tok);

void copy_field(char *dst, size_t cap, const char *src);
void reset_store(void);
int find_index(const char *tid);
Task *find_task(const char *tid);
bool project_exists(const char *name);
void touch_project(const char *name);
bool insert_task(const Task *rec);
bool restore_task(const Task *rec);
bool replace_at(int idx, const Task *rec);
bool remove_at(int idx);
bool remove_by_id(const char *tid);
int total_tasks(void);
int project_total(const char *name);

void reset_history(void);
int history_depth(void);
void record_action(const char *kind, const Task *snap, const char *tid);
bool undo_actions(int n);

void cmd_add(char **toks, int ntok);
void cmd_set(char **toks, int ntok);
void cmd_assign(char **toks, int ntok);
void cmd_log(char **toks, int ntok);
void cmd_del(char **toks, int ntok);
void cmd_undo(char **toks, int ntok);

void cmd_list(char **toks, int ntok);
void cmd_rank(char **toks, int ntok);
void cmd_stats(char **toks, int ntok);

void summarize(const char *project, Stats *out);
long long median_estimate(const char *project);
void format_stats(const char *project, const Stats *s, char *out, size_t cap);

void dispatch(char **toks, int ntok);

#endif
