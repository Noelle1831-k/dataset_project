#include "app.h"

int total_words(const Story *story) {
    int total = 0;
    for (int i = 0; i < story->scene_count; i += 1) {
        total += story->scenes[i].words;
    }
    return total;
}

int quiz_points(const Story *story) {
    int points = 0;
    for (int i = 0; i < story->scene_count; i += 1) {
        points += story->scenes[i].qcount * story->scenes[i].difficulty;
    }
    return points;
}

int theme_points(const Story *story) {
    int points = 0;
    for (int i = 0; i < story->scene_count; i += 1) {
        int weight = 0;
        if (theme_weight(story->scenes[i].theme, &weight)) {
            points += weight;
        }
    }
    return points;
}

int compare_find(const void *left, const void *right) {
    const FindRow *a = (const FindRow *)left;
    const FindRow *b = (const FindRow *)right;
    if (a->words != b->words) {
        return a->words > b->words ? -1 : 1;
    }
    int by_story = strcmp(a->story, b->story);
    if (by_story != 0) {
        return by_story;
    }
    return strcmp(a->scene, b->scene);
}

int find_scenes(const State *state, const char *theme, int min_words, FindRow *rows, int limit) {
    int count = 0;
    for (int i = 0; i < MAX_STORIES; i += 1) {
        const Story *story = &state->stories[i];
        if (!story->used) {
            continue;
        }
        for (int j = 0; j < story->scene_count; j += 1) {
            const Scene *scene = &story->scenes[j];
            if (strcmp(scene->theme, theme) != 0) {
                continue;
            }
            if (scene->words < min_words) {
                continue;
            }
            if (count >= limit) {
                break;
            }
            copy_text(rows[count].story, ID_LEN, story->id);
            copy_text(rows[count].scene, ID_LEN, scene->id);
            rows[count].words = scene->words;
            count += 1;
        }
    }
    qsort(rows, (size_t)count, sizeof(FindRow), compare_find);
    return count;
}
