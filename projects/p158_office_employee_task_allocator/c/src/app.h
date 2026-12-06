#ifndef P158_APP_H
#define P158_APP_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_EMPS 128
#define MAX_TASKS 512
#define MAX_SKILLS 8
#define MAX_SKILL_LEN 16
#define MAX_NAME_LEN 24
#define MAX_TITLE_LEN 32
#define MAX_HISTORY 1024
#define MAX_TOKENS 10
#define MAX_WORD 140
#define MAX_LINE 1024
#define MAX_INT 1000000000LL

typedef struct {
    int id;
    char name[MAX_NAME_LEN + 1];
    char skills[MAX_SKILLS][MAX_SKILL_LEN + 1];
    int skill_count;
    int cap;
} Employee;

typedef struct {
    int id;
    char title[MAX_TITLE_LEN + 1];
    char skill[MAX_SKILL_LEN + 1];
    int hours;
    int priority;
    int deadline;
    int emp;
    int pct;
} Task;

typedef struct {
    Employee emps[MAX_EMPS];
    Task tasks[MAX_TASKS];
    int emp_count;
    int task_count;
} Store;

typedef struct {
    char kind[8];
    int id;
    int prev_emp;
    int prev_pct;
} Delta;

typedef struct {
    Delta items[MAX_HISTORY];
    int count;
} History;

typedef struct {
    char *toks[MAX_TOKENS];
    int count;
} Tokens;

/* parser.c */
void tokenize_line(char *line, Tokens *out);
int parse_int(const char *tok, long long *out);
int is_word(const char *tok, size_t limit);
int parse_skills(const char *tok, char out[MAX_SKILLS][MAX_SKILL_LEN + 1], int *count);
int in_range(long long value, int low, int high);

/* store.c */
void copy_text(char *dst, size_t size, const char *src);
Employee *find_emp(Store *st, int eid);
Task *find_task(Store *st, int tid);
void insert_emp(Store *st, const Employee *emp);
void insert_task(Store *st, const Task *task);
int delete_emp(Store *st, int eid);
int delete_task(Store *st, int tid);
int emp_load(Store *st, int eid);
int emp_active_count(Store *st, int eid);
int emp_has_skill(const Employee *emp, const char *skill);
int util_bp(int load, int capacity);
const char *task_state(const Task *task);
void sort_emps_by_id(Employee **rows, int n);
void sort_tasks_by_id(Task **rows, int n);
void sort_tasks_emp_view(Task **rows, int n);
void sort_tasks_overdue(Task **rows, int n);
void sort_tasks_search(Task **rows, int n);

/* mutations.c */
void add_emp(Store *st, char **args, int argc, History *hist);
void add_task(Store *st, char **args, int argc, History *hist);
void assign_task(Store *st, char **args, int argc, History *hist);
void move_task(Store *st, char **args, int argc, History *hist);
void progress_task(Store *st, char **args, int argc, History *hist);

/* history.c */
void history_record(History *hist, const char *kind, int id, int prev_emp, int prev_pct);
void undo_last(Store *st, History *hist);

/* query.c */
void report(Store *st, char **args, int argc);

/* ranking.c */
void rank_emps(Store *st, int k);

/* analytics.c */
void print_task(const Task *task);
int priority_sum(Store *st);
int avg_priority_bp(Store *st);
void print_stats(Store *st, int day);

#endif
