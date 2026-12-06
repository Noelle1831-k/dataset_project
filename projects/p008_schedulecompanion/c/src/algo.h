#ifndef ALGO_H
#define ALGO_H

#include "types.h"

int task_end(const Task *t);
Status task_status(const Task *t);
const char *status_name(Status st);
double average_of(int total, int count);
int recommend_score(const Task *t);
int compare_alloc(const Task *a, const Task *b);
int compare_id(const Task *a, const Task *b);
int alloc_weight(const Task *t);
int compare_recommend(const Task *a, const Task *b);
int compare_query(const Task *a, const Task *b);
void sort_tasks(Task **items, int n, int (*cmp)(const Task *a, const Task *b));
int overlaps(int start, int duration, const Interval *iv, int ivn);
int greedy_allocate(Task **tasks, int n, Interval *iv, int *ivn, int *cursor, Task **assigned);
void load_buckets(Task **tasks, int n, int *counts);
void busiest_bucket(const int *counts, int *minute, int *best);
int in_window(int progress, int lo, int hi);

#endif
