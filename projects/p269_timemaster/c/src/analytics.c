#include "app.h"

typedef struct {
    char tag[MAX_TAG + 1];
    int count;
    int minutes;
    int spent;
} TagRow;

static int collect_tags(const State *st, TagRow *rows, int max) {
    int n = 0;
    for (int i = 0; i < st->count; i++) {
        const Task *task = &st->tasks[i];
        int found = -1;
        for (int j = 0; j < n; j++) {
            if (strcmp(rows[j].tag, task->tag) == 0) {
                found = j;
                break;
            }
        }
        if (found < 0) {
            if (n >= max) {
                continue;
            }
            found = n;
            memset(&rows[n], 0, sizeof(TagRow));
            strncpy(rows[n].tag, task->tag, MAX_TAG);
            rows[n].tag[MAX_TAG] = '\0';
            n++;
        }
        rows[found].count++;
        rows[found].minutes += task->minutes;
        rows[found].spent += task->spent;
    }
    for (int i = 1; i < n; i++) {
        TagRow key = rows[i];
        int j = i - 1;
        while (j >= 0) {
            bool better = rows[j].count < key.count;
            bool tie = rows[j].count == key.count && strcmp(rows[j].tag, key.tag) > 0;
            if (!better && !tie) {
                break;
            }
            rows[j + 1] = rows[j];
            j--;
        }
        rows[j + 1] = key;
    }
    return n;
}

void cmd_stats(State *st) {
    int total = st->count;
    int active = count_state(st, ST_ACTIVE);
    int done = count_state(st, ST_DONE);
    int missed = count_state(st, ST_MISSED);
    int sum_rem = 0;
    int sum_spent = 0;
    int sum_prio = 0;
    for (int i = 0; i < st->count; i++) {
        sum_rem += st->tasks[i].rem;
        sum_spent += st->tasks[i].spent;
        sum_prio += st->tasks[i].prio;
    }
    int avg = total == 0 ? 0 : (sum_prio * 100) / total;
    TagRow rows[MAX_TASKS];
    int n = collect_tags(st, rows, MAX_TASKS);
    const char *best = "-";
    if (n > 0) {
        best = rows[0].tag;
    }
    printf("OK STATS %d %d %d %d %d %d %d %s\n", total, active, done, missed,
           sum_rem, sum_spent, avg, best);
}

void cmd_tags(State *st) {
    TagRow rows[MAX_TASKS];
    int n = collect_tags(st, rows, MAX_TASKS);
    printf("OK TAGS %d\n", n);
    for (int i = 0; i < n; i++) {
        printf("TAG %s %d %d %d\n", rows[i].tag, rows[i].count, rows[i].minutes,
               rows[i].spent);
    }
}
