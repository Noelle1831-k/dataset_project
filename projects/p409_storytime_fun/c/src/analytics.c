#include "app.h"

static int compare_int(const void *left, const void *right) {
    int a = *(const int *)left;
    int b = *(const int *)right;
    if (a < b) {
        return -1;
    }
    if (a > b) {
        return 1;
    }
    return 0;
}

int word_median(const int *words, int count) {
    if (count == 0) {
        return 0;
    }
    if (count % 2 == 1) {
        return words[count / 2];
    }
    int left = words[count / 2 - 1];
    int right = words[count / 2];
    return (left + right) / 2;
}

const char *stats_line(const Story *story) {
    static char buffer[512];
    int words[MAX_STORY_SCENES];
    for (int i = 0; i < story->scene_count; i += 1) {
        words[i] = story->scenes[i].words;
    }
    qsort(words, (size_t)story->scene_count, sizeof(int), compare_int);
    int count = story->scene_count;
    int total = total_words(story);
    int mean = count > 0 ? total / count : 0;
    int median = word_median(words, count);
    int low = count > 0 ? words[0] : 0;
    int high = count > 0 ? words[count - 1] : 0;
    int quiz = quiz_points(story);
    int score = readiness(story);
    snprintf(buffer, sizeof(buffer), "STATS %s %d %d %d %d %d %d %d %d",
             story->id, count, total, mean, median, low, high, quiz, score);
    return buffer;
}
