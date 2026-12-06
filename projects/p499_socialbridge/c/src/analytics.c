#include "app.h"

static void best_field(State *state, char *out) {
    int i = 0;
    int best_count = -1;
    set_text(out, FIELD_LEN, "none");
    if (state->profile_count == 0) {
        return;
    }
    while (i < state->profile_count) {
        int j = 0;
        int count = 0;
        while (j < state->profile_count) {
            if (strcmp(state->profiles[i].field, state->profiles[j].field) == 0) {
                count += 1;
            }
            j += 1;
        }
        if (count > best_count ||
            (count == best_count && strcmp(state->profiles[i].field, out) < 0)) {
            set_text(out, FIELD_LEN, state->profiles[i].field);
            best_count = count;
        }
        i += 1;
    }
}

void run_stats(State *state, char **args, int nargs) {
    int users = state->profile_count;
    int pros = 0;
    int students = 0;
    int score_total = 0;
    int cap_total = 0;
    int pending = 0;
    int accepted = 0;
    int declined = 0;
    int resolved = 0;
    int average = 0;
    int rate = 0;
    int fill = 0;
    int i = 0;
    char field[FIELD_LEN];
    (void)args;
    if (nargs != 0) {
        printf("ERR ARGS\n");
        return;
    }
    while (i < state->profile_count) {
        Profile *profile = &state->profiles[i];
        score_total += profile->score;
        if (strcmp(profile->role, "pro") == 0) {
            pros += 1;
            cap_total += profile->cap;
        } else {
            students += 1;
        }
        i += 1;
    }
    i = 0;
    while (i < state->request_count) {
        if (strcmp(state->requests[i].status, "pending") == 0) {
            pending += 1;
        } else if (strcmp(state->requests[i].status, "accepted") == 0) {
            accepted += 1;
        } else {
            declined += 1;
        }
        i += 1;
    }
    resolved = accepted + declined;
    average = users > 0 ? score_total / users : 0;
    rate = resolved > 0 ? accepted * 10000 / resolved : 0;
    fill = cap_total > 0 ? accepted * 10000 / cap_total : 0;
    best_field(state, field);
    printf("STATS users=%d pros=%d students=%d requests=%d pending=%d "
           "accepted=%d declined=%d messages=%d avg_score=%d top_field=%s "
           "accept_rate=%d fill=%d\n",
           users, pros, students, state->request_count, pending, accepted,
           declined, state->message_count, average, field, rate, fill);
}
