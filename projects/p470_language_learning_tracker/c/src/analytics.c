#include "app.h"

int progress_bps(long long total_minutes, int target) {
    long long raw;
    if (target <= 0) {
        return 0;
    }
    raw = (total_minutes * 10000LL) / target;
    if (raw > 10000LL) {
        raw = 10000LL;
    }
    return (int)raw;
}

long long all_minutes(const State *state, int gid) {
    long long total = 0;
    int index;
    for (index = 0; index < state->session_count; index++) {
        if (state->sessions[index].gid == gid) {
            total += state->sessions[index].minutes;
        }
    }
    return total;
}

void word_average(const State *state, int gid, int *count, int *average) {
    int found = 0;
    long long total = 0;
    int index;
    for (index = 0; index < state->word_count; index++) {
        if (state->words[index].gid == gid) {
            found++;
            total += state->words[index].mastery;
        }
    }
    *count = found;
    *average = found == 0 ? 0 : (int)(total / found);
}
