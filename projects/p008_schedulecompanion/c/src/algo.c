#include "algo.h"

int task_end(const Task *t) {
    if (t->slot <= 0) {
        return 0;
    }
    return t->slot + t->duration;
}

Status task_status(const Task *t) {
    if (t->progress >= 100) {
        return ST_DONE;
    } else if (t->progress >= 70) {
        return ST_PROGRESSING;
    } else if (t->progress >= 30) {
        return ST_ACTIVE;
    }
    return ST_PLAN;
}

const char *status_name(Status st) {
    if (st == ST_DONE) {
        return "done";
    } else if (st == ST_PROGRESSING) {
        return "progressing";
    } else if (st == ST_ACTIVE) {
        return "active";
    }
    return "plan";
}

double average_of(int total, int count) {
    if (count == 0) {
        return 0.0;
    }
    return (double)total / (double)count;
}

int recommend_score(const Task *t) {
    int bonus = t->duration <= 60 ? 50 : 0;
    return t->priority * 1000 + (100 - t->progress) * 5 + bonus;
}

int alloc_weight(const Task *t) {
    int weight = 100 - t->progress;
    return -(t->priority * 100 + weight);
}

int compare_id(const Task *a, const Task *b) {
    return a->id < b->id ? -1 : (a->id > b->id ? 1 : 0);
}

int compare_alloc(const Task *a, const Task *b) {
    int wa = alloc_weight(a);
    int wb = alloc_weight(b);
    if (wa != wb) {
        return wa < wb ? -1 : 1;
    }
    if (a->duration != b->duration) {
        return a->duration < b->duration ? -1 : 1;
    }
    return a->id < b->id ? -1 : (a->id > b->id ? 1 : 0);
}

int compare_recommend(const Task *a, const Task *b) {
    int sa = recommend_score(a);
    int sb = recommend_score(b);
    if (sa != sb) {
        return sa > sb ? -1 : 1;
    }
    if (a->duration != b->duration) {
        return a->duration < b->duration ? -1 : 1;
    }
    return a->id < b->id ? -1 : (a->id > b->id ? 1 : 0);
}

int compare_query(const Task *a, const Task *b) {
    if (a->priority != b->priority) {
        return a->priority > b->priority ? -1 : 1;
    }
    if (a->progress != b->progress) {
        return a->progress > b->progress ? -1 : 1;
    }
    return a->id < b->id ? -1 : (a->id > b->id ? 1 : 0);
}

void sort_tasks(Task **items, int n, int (*cmp)(const Task *a, const Task *b)) {
    int i = 1;
    while (i < n) {
        Task *key = items[i];
        int j = i - 1;
        while (j >= 0 && cmp(items[j], key) > 0) {
            items[j + 1] = items[j];
            j -= 1;
        }
        items[j + 1] = key;
        i += 1;
    }
}

int overlaps(int start, int duration, const Interval *iv, int ivn) {
    int end = start + duration;
    int i;
    for (i = 0; i < ivn; i++) {
        if (start < iv[i].b && iv[i].a < end) {
            return 1;
        }
    }
    return 0;
}

int greedy_allocate(Task **tasks, int n, Interval *iv, int *ivn, int *cursor, Task **assigned) {
    Task *queue[MAX_TASKS];
    Task *retry[MAX_TASKS];
    int qn = 0;
    int an = 0;
    int rounds = 0;
    int i;
    for (i = 0; i < n; i++) {
        if (tasks[i]->slot == 0) {
            queue[qn] = tasks[i];
            qn += 1;
        }
    }
    sort_tasks(queue, qn, compare_alloc);
    *cursor = 0;
    while (qn > 0 && rounds <= n) {
        int rn = 0;
        rounds += 1;
        for (i = 0; i < qn; i++) {
            Task *t = queue[i];
            int start = *cursor;
            if (!overlaps(start, t->duration, iv, *ivn)) {
                t->slot = start > 0 ? start : 1;
                iv[*ivn].a = t->slot;
                iv[*ivn].b = t->slot + t->duration;
                *ivn += 1;
                *cursor = t->slot + t->duration;
                assigned[an] = t;
                an += 1;
                continue;
            }
            int nxt = -1;
            int k;
            for (k = 0; k < *ivn; k++) {
                if (iv[k].b >= start) {
                    nxt = iv[k].b;
                    break;
                }
            }
            *cursor = nxt > *cursor ? nxt : *cursor + 1;
            retry[rn] = t;
            rn += 1;
        }
        for (i = 0; i < rn; i++) {
            queue[i] = retry[i];
        }
        qn = rn;
    }
    return an;
}

void load_buckets(Task **tasks, int n, int *counts) {
    int i;
    int j;
    for (j = 0; j < BUCKETS; j++) {
        counts[j] = 0;
    }
    for (i = 0; i < n; i++) {
        if (tasks[i]->slot <= 0) {
            continue;
        }
        int idx = tasks[i]->slot / BUCKET;
        if (idx >= BUCKETS) {
            idx = BUCKETS - 1;
        }
        counts[idx] += 1;
    }
}

void busiest_bucket(const int *counts, int *minute, int *best) {
    int idx = -1;
    int i;
    *best = 0;
    for (i = 0; i < BUCKETS; i++) {
        if (counts[i] > *best) {
            *best = counts[i];
            idx = i;
        }
    }
    *minute = idx >= 0 ? idx * BUCKET : 0;
}

int in_window(int progress, int lo, int hi) {
    return progress >= lo && progress <= hi;
}
