#include "app.h"

typedef struct {
    char muscle[NAME_LEN];
    int minutes;
    int calories;
} MuscleRow;

static int compare_totals(const void *left, const void *right) {
    const MuscleRow *a = (const MuscleRow *)left;
    const MuscleRow *b = (const MuscleRow *)right;
    if (a->calories != b->calories) {
        return a->calories > b->calories ? -1 : 1;
    }
    return strcmp(a->muscle, b->muscle);
}

static int collect_rows(User *user, MuscleRow *rows) {
    int count = 0;
    for (int i = 0; i < user->session_count; ++i) {
        Session *session = &user->sessions[i];
        int slot = -1;
        for (int j = 0; j < count; ++j) {
            if (strcmp(rows[j].muscle, session->muscle) == 0) {
                slot = j;
                break;
            }
        }
        if (slot < 0) {
            slot = count;
            snprintf(rows[slot].muscle, NAME_LEN, "%s", session->muscle);
            rows[slot].minutes = 0;
            rows[slot].calories = 0;
            count += 1;
        }
        rows[slot].minutes += session->minutes;
        rows[slot].calories += session->calories;
    }
    return count;
}

static void best_muscle(MuscleRow *rows, int count, char *out, size_t cap) {
    snprintf(out, cap, "-");
    int best_cal = -1;
    for (int i = 0; i < count; ++i) {
        if (rows[i].calories > best_cal) {
            snprintf(out, cap, "%s", rows[i].muscle);
            best_cal = rows[i].calories;
        } else if (rows[i].calories == best_cal && strcmp(rows[i].muscle, out) < 0) {
            snprintf(out, cap, "%s", rows[i].muscle);
        }
    }
}

void cmd_stat(AppState *state, const Tokens *args, Lines *out) {
    if (args->count != 2) {
        lines_add(out, "ERR ARG");
        return;
    }
    User *user = find_user(state, args->tokens[1]);
    if (user == NULL) {
        lines_add(out, "ERR NOUSER");
        return;
    }
    MuscleRow rows[MUSCLE_COUNT];
    int count = collect_rows(user, rows);
    int average = 0;
    if (user->session_count > 0) {
        average = user->total_cal / user->session_count;
    }
    char top[NAME_LEN];
    best_muscle(rows, count, top, NAME_LEN);
    char line[LINE_LEN];
    snprintf(line, LINE_LEN, "STAT %s %d %d %d %d %s %d", user->uid, user->session_count,
             user->total_min, user->total_cal, average, top, count);
    lines_add(out, line);
    qsort(rows, (size_t)count, sizeof(MuscleRow), compare_totals);
    for (int i = 0; i < count; ++i) {
        snprintf(line, LINE_LEN, "MUSCLE %s %d %d", rows[i].muscle, rows[i].minutes,
                 rows[i].calories);
        lines_add(out, line);
    }
}
