#include "app.h"

static int compare_plays(const void *left, const void *right) {
    const Play *a = (const Play *)left;
    const Play *b = (const Play *)right;
    if (a->total != b->total) {
        return a->total > b->total ? -1 : 1;
    }
    if (a->spend != b->spend) {
        return a->spend < b->spend ? -1 : 1;
    }
    return strcmp(a->pid, b->pid);
}

ErrorCode rank_lines(Challenge *challenge, int limit, Output *out) {
    Play ordered[MAX_PLAYS];
    int count = 0;
    for (int i = 0; i < challenge->play_count; i += 1) {
        int index = find_play_index(challenge, challenge->play_order[i]);
        if (index >= 0) {
            ordered[count] = challenge->plays[index];
            count += 1;
        }
    }
    qsort(ordered, (size_t)count, sizeof(Play), compare_plays);
    int shown = limit;
    if (shown > count) {
        shown = count;
    }
    char line[OUT_LEN];
    snprintf(line, sizeof(line), "RANK %s %d", challenge->id, shown);
    output_add(out, line);
    for (int i = 0; i < shown; i += 1) {
        const Play *play = &ordered[i];
        snprintf(line, sizeof(line), "ENTRY %d %s %d %d %d", i + 1, play->pid,
            play->total, play->spend, play->valid);
        output_add(out, line);
    }
    return ERR_NONE;
}
