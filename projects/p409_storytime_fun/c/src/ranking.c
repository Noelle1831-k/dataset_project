#include "app.h"

int readiness(const Story *story) {
    int words = total_words(story);
    int themes = theme_points(story);
    int chars = 0;
    for (int i = 0; i < story->scene_count; i += 1) {
        int weight = 0;
        if (char_weight(story->scenes[i].character, &weight)) {
            chars += weight;
        }
    }
    int quiz = quiz_points(story);
    int span = story->age_max - story->age_min;
    int raw = words / 20 + themes * 2 + chars * 3 + quiz * 2 + span * 2;
    if (raw > 100) {
        return 100;
    }
    return raw;
}

int compare_rank(const void *left, const void *right) {
    const RankRow *a = (const RankRow *)left;
    const RankRow *b = (const RankRow *)right;
    if (a->score != b->score) {
        return a->score > b->score ? -1 : 1;
    }
    if (a->words != b->words) {
        return a->words > b->words ? -1 : 1;
    }
    return strcmp(a->id, b->id);
}

int rank_stories(const State *state, int limit, RankRow *rows) {
    int count = 0;
    for (int i = 0; i < MAX_STORIES; i += 1) {
        const Story *story = &state->stories[i];
        if (!story->used) {
            continue;
        }
        copy_text(rows[count].id, ID_LEN, story->id);
        rows[count].score = readiness(story);
        rows[count].words = total_words(story);
        count += 1;
    }
    qsort(rows, (size_t)count, sizeof(RankRow), compare_rank);
    if (count > limit) {
        count = limit;
    }
    return count;
}
