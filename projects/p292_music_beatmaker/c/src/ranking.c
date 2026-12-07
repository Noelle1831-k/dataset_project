#include "app.h"

int score_event(const App *app, const Hit *hit) {
    int grid = app->grid;
    int half = grid / 2;
    int quantized = ((hit->step + half) / grid) * grid;
    if (quantized > 63) {
        quantized = 63;
    }
    int downbeat = hit->step % grid == 0 ? 20 : 0;
    int swing_bonus = hit->step % 2 == 1 ? app->swing / 10 : 0;
    return hit->vel * 100 + (63 - quantized) * 5 + downbeat + swing_bonus;
}

static int compare_rank(const void *left_ptr, const void *right_ptr) {
    const RankEntry *left = (const RankEntry *)left_ptr;
    const RankEntry *right = (const RankEntry *)right_ptr;
    if (left->score != right->score) {
        return left->score > right->score ? -1 : 1;
    }
    if (left->hit.vel != right->hit.vel) {
        return left->hit.vel > right->hit.vel ? -1 : 1;
    }
    if (left->hit.step != right->hit.step) {
        return left->hit.step < right->hit.step ? -1 : 1;
    }
    return strcmp(left->hit.id, right->hit.id);
}

int top_ranked(const App *app, int limit, RankRow *rows) {
    RankEntry entries[MAX_HITS];
    int count = app->hit_count;
    for (int index = 0; index < count; index += 1) {
        entries[index].hit = app->hits[index];
        entries[index].score = score_event(app, &app->hits[index]);
    }
    qsort(entries, (size_t)count, sizeof(RankEntry), compare_rank);
    if (limit < count) {
        count = limit;
    }
    for (int index = 0; index < count; index += 1) {
        rows[index].rank = index + 1;
        copy_text(rows[index].id, MAX_ID, entries[index].hit.id);
        rows[index].score = entries[index].score;
    }
    return count;
}
