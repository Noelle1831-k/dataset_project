#ifndef OWB_APP_H
#define OWB_APP_H

#include <stddef.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_EMPLOYEES 1024
#define MAX_TASKS 4096
#define MAX_HISTORY 8192
#define TOKEN_SIZE 64
#define TOKEN_LIMIT 31
#define RESP_MAX_LINES 2048
#define RESP_LINE_SIZE 160
#define MAX_ARGS 8

#define TASK_PENDING 0
#define TASK_ACTIVE 1
#define TASK_DONE 2

#define UNDO_DEL_EMP 1
#define UNDO_DEL_TASK 2
#define UNDO_RESTORE_TASK 3

typedef struct {
    int id;
    char name[TOKEN_SIZE];
    char skill[TOKEN_SIZE];
    int capacity;
} Employee;

typedef struct {
    int id;
    char project[TOKEN_SIZE];
    char skill[TOKEN_SIZE];
    int effort;
    int priority;
    int status;
    int emp;
} Task;

typedef struct {
    int kind;
    Employee emp;
    Task task;
} UndoRecord;

typedef struct {
    Employee emps[MAX_EMPLOYEES];
    int emp_count;
    Task tasks[MAX_TASKS];
    int task_count;
    UndoRecord history[MAX_HISTORY];
    int history_count;
} Store;

typedef struct {
    int count;
    char lines[RESP_MAX_LINES][RESP_LINE_SIZE];
} Response;

int split_line(char *line, char tokens[][TOKEN_SIZE], int max_tokens);
void upper_ascii(char *text);
int parse_int(const char *token, int low, int high, int *value);
int valid_token(const char *token);
int validate_employee_args(char args[][TOKEN_SIZE], int count, Employee *record, char error[16]);
int validate_task_args(char args[][TOKEN_SIZE], int count, Task *record, char error[16]);
int parse_task_id(char args[][TOKEN_SIZE], int count, int *task_id, char error[16]);

void init_store(Store *state);
int find_emp(const Store *state, int emp_id);
int find_task(const Store *state, int task_id);
long long emp_load(const Store *state, int emp_id);
int active_task_count(const Store *state, int emp_id);
void insert_emp(Store *state, const Employee *emp);
void insert_task(Store *state, const Task *task);
int remove_emp(Store *state, int emp_id);
int remove_task(Store *state, int task_id);
void push_history(Store *state, const UndoRecord *record);
void copy_task(const Task *source, Task *target);
const char *task_status_name(int status);
void response_clear(Response *response);
void response_add(Response *response, const char *line);
void response_error(Response *response, const char *code);

void record_emp_add(Store *state, const Employee *emp);
void record_task_add(Store *state, const Task *task);
void record_task_change(Store *state, const Task *task);
void record_task_delete(Store *state, const Task *task);
void undo_last(Store *state, Response *response);

void filter_tasks(const Store *state, const char *status, int *indices, int *count);
int is_eligible(const Store *state, const Employee *emp, const Task *task);
int skill_candidates(const Store *state, const Task *task, int *indices);
void cmd_list(const Store *state, char args[][TOKEN_SIZE], int count, Response *response);

void cmd_add(Store *state, char args[][TOKEN_SIZE], int count, Response *response);
void cmd_task(Store *state, char args[][TOKEN_SIZE], int count, Response *response);
void cmd_set(Store *state, char args[][TOKEN_SIZE], int count, Response *response);
void cmd_auto(Store *state, char args[][TOKEN_SIZE], int count, Response *response);
void cmd_done(Store *state, char args[][TOKEN_SIZE], int count, Response *response);
void cmd_delete(Store *state, char args[][TOKEN_SIZE], int count, Response *response);

typedef struct {
    int id;
    char name[TOKEN_SIZE];
    long long load;
    long long remaining;
} RankView;

int compare_views(const void *left, const void *right);
int employee_views(const Store *state, RankView *views);
int rank_employees(const Store *state, RankView *views);
void cmd_top(const Store *state, char args[][TOKEN_SIZE], int count, Response *response);

typedef struct {
    int emps;
    int tasks;
    int active;
    int done;
    int pending;
    long long effort;
    long long mean;
    long long max_load;
} Stats;

void summarize(const Store *state, Stats *data);
void cmd_stats(const Store *state, char args[][TOKEN_SIZE], int count, Response *response);

void dispatch(Store *state, char tokens[][TOKEN_SIZE], int count, Response *response);
int run_stream(void);

#endif
