#include "app.h"

static int compare_sessions(const void *left, const void *right) {
    const Session *a = *(const Session * const *)left;
    const Session *b = *(const Session * const *)right;
    if (a->day != b->day) {
        return a->day < b->day ? -1 : 1;
    }
    return a->id < b->id ? -1 : (a->id > b->id ? 1 : 0);
}

void query_goal(State *state, int gid, int low, int high) {
    const Session *selected[SESSION_MAX];
    int count = 0;
    int index;
    int days = 0;
    int low_min = 0;
    int high_min = 0;
    long long total = 0;
    int word_count = 0;
    int word_avg = 0;
    Goal *goal = find_goal(state, gid);
    for (index = 0; index < state->session_count; index++) {
        Session *session = &state->sessions[index];
        if (session->gid == gid && low <= session->day && session->day <= high) {
            selected[count] = session;
            count++;
        }
    }
    qsort(selected, (size_t)count, sizeof(Session *), compare_sessions);
    for (index = 0; index < count; index++) {
        const Session *session = selected[index];
        printf("SESSION %d %d %d\n", session->id, session->day, session->minutes);
        total += session->minutes;
        if (index == 0 || session->day != selected[index - 1]->day) {
            days++;
        }
        if (low_min == 0 || session->minutes < low_min) {
            low_min = session->minutes;
        }
        if (high_min == 0 || session->minutes > high_min) {
            high_min = session->minutes;
        }
    }
    printf("SESSIONS %d %lld %d %d %d\n", count, total, days, low_min, high_min);
    printf("PROGRESS %d\n", progress_bps(all_minutes(state, gid), goal->target));
    word_average(state, gid, &word_count, &word_avg);
    printf("WORDS %d %d\n", word_count, word_avg);
}
