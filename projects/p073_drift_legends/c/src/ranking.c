#include "app.h"

static int better(const Run *left, const Run *right) {
    if (left->score != right->score) {
        return left->score > right->score;
    }
    return left->run_id < right->run_id;
}

int rank_runs(const Run *runs, int count, int limit, Run *out) {
    int index = 0;
    while (index < count) {
        out[index] = runs[index];
        index += 1;
    }
    index = 1;
    while (index < count) {
        Run current = out[index];
        int pos = index - 1;
        while (pos >= 0 && better(&current, &out[pos])) {
            out[pos + 1] = out[pos];
            pos -= 1;
        }
        out[pos + 1] = current;
        index += 1;
    }
    if (limit < count) {
        return limit;
    }
    return count;
}

void format_rank_header(int shown, char *out, size_t cap) {
    snprintf(out, cap, "RANK %d", shown);
}

void format_rank_entry(int position, const Run *entry, char *out, size_t cap) {
    snprintf(out, cap, "%d %d %lld %s %s", position, entry->run_id, entry->score,
             entry->car, entry->track);
}
