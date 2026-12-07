#include "common.h"

static int metric_load_cmp(const void *left, const void *right) {
    int64_t a = *(const int64_t *)left;
    int64_t b = *(const int64_t *)right;
    if (a < b) {
        return -1;
    }
    if (a > b) {
        return 1;
    }
    return 0;
}

StatusCode met_report(Registry *registry, const char *uid_token,
                      Response *response) {
    StatusCode status = lex_uid(uid_token);
    if (status != ST_OK) {
        return status;
    }
    User *user = reg_find(registry, uid_token);
    if (user == NULL) {
        return ST_NOT_FOUND;
    }
    if (user->entry_count == 0) {
        return ST_EMPTY;
    }
    int64_t loads[MAX_USER_ENTRIES];
    char muscles[16][16];
    int64_t muscle_totals[16];
    int muscle_count = 0;
    int64_t total = 0;
    for (int index = 0; index < user->entry_count; index++) {
        WorkoutEntry *entry = &user->entries[index];
        loads[index] = entry->load;
        total += entry->load;
        int found = -1;
        for (int prior = 0; prior < muscle_count; prior++) {
            if (strcmp(muscles[prior], entry->muscle) == 0) {
                found = prior;
                break;
            }
        }
        if (found < 0) {
            found = muscle_count;
            snprintf(muscles[found], sizeof(muscles[found]), "%s", entry->muscle);
            muscle_totals[found] = 0;
            muscle_count++;
        }
        muscle_totals[found] += entry->load;
    }
    int count = user->entry_count;
    qsort(loads, (size_t)count, sizeof(int64_t), metric_load_cmp);
    int64_t median = 0;
    if (count % 2 == 1) {
        median = loads[count / 2];
    } else {
        median = (loads[count / 2 - 1] + loads[count / 2]) / 2;
    }
    int p90_index = ((count - 1) * 9) / 10;
    int top_index = 0;
    for (int index = 1; index < muscle_count; index++) {
        if (muscle_totals[index] > muscle_totals[top_index] ||
            (muscle_totals[index] == muscle_totals[top_index] &&
             strcmp(muscles[index], muscles[top_index]) < 0)) {
            top_index = index;
        }
    }
    char line[MAX_LINE_BYTES];
    snprintf(line, sizeof(line),
             "REPORT %s sessions=%d total=%" PRId64 " mean=%" PRId64
             " median=%" PRId64 " max=%" PRId64 " p90=%" PRId64 " top=%s",
             uid_token, count, total, total / count, median, loads[count - 1],
             loads[p90_index], muscles[top_index]);
    resp_add(response, line);
    return ST_OK;
}
