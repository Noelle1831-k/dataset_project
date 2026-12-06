#include "app.h"

#define PM_DONE_BONUS 400
#define PM_LATE_PENALTY 400
#define PM_SCORE_UNIT 5

int score_of(const Project *project) {
    int score = (project->progress * project->priority) / PM_SCORE_UNIT;
    if (project->status == PM_STATUS_DONE) {
        score += PM_DONE_BONUS;
    } else if (project->status == PM_STATUS_LATE) {
        score -= PM_LATE_PENALTY;
    }
    if (score < 0) {
        score = 0;
    }
    return score;
}

static int rank_compare(const void *left, const void *right) {
    Project *a = *(Project **)left;
    Project *b = *(Project **)right;
    int left_score = score_of(a);
    int right_score = score_of(b);
    if (left_score != right_score) {
        return right_score - left_score;
    }
    if (a->progress != b->progress) {
        return b->progress - a->progress;
    }
    return strcmp(a->id, b->id);
}

int build_ranked(State *state, Project **out, int cap) {
    int count = 0;
    int index = 0;
    while (index < state->project_count && count < cap) {
        if (state->projects[index].active) {
            out[count] = &state->projects[index];
            count += 1;
        }
        index += 1;
    }
    if (count > 1) {
        qsort(out, (size_t)count, sizeof(Project *), rank_compare);
    }
    return count;
}

int top_k(State *state, int limit, Project **out, int cap) {
    int count = build_ranked(state, out, cap);
    if (limit <= 0 || limit >= count) {
        return count;
    }
    return limit;
}
