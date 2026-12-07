#include "app.h"

static int compare_province(const void *left_raw, const void *right_raw) {
    const Province *left = (const Province *)left_raw;
    const Province *right = (const Province *)right_raw;
    int left_score = province_score(left);
    int right_score = province_score(right);
    if (left_score != right_score) {
        return right_score > left_score ? 1 : -1;
    }
    return left->pid - right->pid;
}

void rank_command(const GameState *state, int k, char *out, size_t cap) {
    if (state->n <= 0) {
        snprintf(out, cap, "ERR STATE");
        return;
    }
    if (k < 1) {
        snprintf(out, cap, "ERR ARG");
        return;
    }
    int limit = k <= state->n ? k : state->n;
    Province ordered[MAX_PROV];
    for (int index = 0; index < state->n; ++index) {
        ordered[index] = state->provinces[index];
    }
    qsort(ordered, (size_t)state->n, sizeof(Province), compare_province);
    out[0] = '\0';
    for (int index = 0; index < limit; ++index) {
        char line[MAX_TOKEN];
        snprintf(line, sizeof(line), "%sRANK %d %d %c", index > 0 ? "\n" : "",
                 ordered[index].pid, province_score(&ordered[index]),
                 ordered[index].owner);
        strcat(out, line);
    }
}
