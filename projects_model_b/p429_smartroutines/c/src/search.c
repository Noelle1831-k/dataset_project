#include "common.h"

static const char *MUSCLES[] = {"legs", "core", "arms", "back", "cardio"};

static int exercise_cmp(const void *left, const void *right) {
    const Exercise *a = (const Exercise *)left;
    const Exercise *b = (const Exercise *)right;
    if (a->minutes != b->minutes) {
        return a->minutes < b->minutes ? -1 : 1;
    }
    return strcmp(a->id, b->id);
}

int srch_filter(const Registry *registry, const char *muscle, int maxmin,
                Exercise *out, int cap) {
    int count = 0;
    for (int i = 0; i < registry->exercise_count && count < cap; i++) {
        const Exercise *ex = &registry->exercises[i];
        if (strcmp(ex->muscle, muscle) == 0 && ex->minutes <= maxmin) {
            out[count] = *ex;
            count++;
        }
    }
    qsort(out, (size_t)count, sizeof(Exercise), exercise_cmp);
    return count;
}

static int leader_cmp(const void *left, const void *right) {
    const LeaderRow *a = (const LeaderRow *)left;
    const LeaderRow *b = (const LeaderRow *)right;
    if (a->score != b->score) {
        return a->score > b->score ? -1 : 1;
    }
    if (a->minutes != b->minutes) {
        return a->minutes > b->minutes ? -1 : 1;
    }
    return strcmp(a->uid, b->uid);
}

int srch_leaderboard(const Registry *registry, int k, LeaderRow *out, int cap) {
    LeaderRow aggregate[MAX_LOGS];
    int count = 0;
    for (int i = 0; i < registry->log_count; i++) {
        const LogEntry *entry = &registry->logs[i];
        int slot = -1;
        for (int j = 0; j < count; j++) {
            if (strcmp(aggregate[j].uid, entry->uid) == 0) {
                slot = j;
                break;
            }
        }
        if (slot < 0) {
            slot = count;
            memset(&aggregate[slot], 0, sizeof(LeaderRow));
            strcpy(aggregate[slot].uid, entry->uid);
            count++;
        }
        aggregate[slot].score += entry->score;
        aggregate[slot].minutes += entry->minutes;
        aggregate[slot].logs += 1;
    }
    qsort(aggregate, (size_t)count, sizeof(LeaderRow), leader_cmp);
    int limit = k;
    if (limit > count) {
        limit = count;
    }
    if (limit > cap) {
        limit = cap;
    }
    for (int i = 0; i < limit; i++) {
        out[i] = aggregate[i];
    }
    return limit;
}

void srch_focus(const Registry *registry, const char *uid, char *out, size_t cap) {
    int64_t loads[5] = {0, 0, 0, 0, 0};
    for (int i = 0; i < registry->routine_count; i++) {
        const Routine *routine = &registry->routines[i];
        if (strcmp(routine->uid, uid) != 0) {
            continue;
        }
        for (int j = 0; j < routine->entry_count; j++) {
            const Exercise *ex = reg_find_exercise((Registry *)registry,
                                                   routine->entries[j]);
            if (ex == NULL) {
                continue;
            }
            for (int m = 0; m < 5; m++) {
                if (strcmp(ex->muscle, MUSCLES[m]) == 0) {
                    loads[m] += (int64_t)ex->minutes * ex->intensity;
                    break;
                }
            }
        }
    }
    int64_t best = 0;
    bool found = false;
    for (int m = 0; m < 5; m++) {
        if (!found || loads[m] > best ||
            (loads[m] == best && strcmp(MUSCLES[m], out) < 0)) {
            if (loads[m] > 0) {
                best = loads[m];
                found = true;
                snprintf(out, cap, "%s", MUSCLES[m]);
            }
        }
    }
    if (!found) {
        snprintf(out, cap, "%s", "none");
    }
}
