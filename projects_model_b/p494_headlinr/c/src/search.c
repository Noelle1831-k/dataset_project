#include "common.h"

static int compare_rows(const void *left_raw, const void *right_raw) {
    const FeedRow *left = (const FeedRow *)left_raw;
    const FeedRow *right = (const FeedRow *)right_raw;
    if (left->score != right->score) return left->score > right->score ? -1 : 1;
    if (left->article.quality != right->article.quality) {
        return left->article.quality > right->article.quality ? -1 : 1;
    }
    if (left->article.length != right->article.length) {
        return left->article.length < right->article.length ? -1 : 1;
    }
    int by_id = strcmp(left->article.id, right->article.id);
    return by_id < 0 ? -1 : (by_id > 0 ? 1 : 0);
}

int srch_build(Registry *registry, Preferences *preferences, const char *topic,
               const char *source, int limit, FeedRow *rows, int capacity) {
    int count = 0;
    for (int index = 0; index < registry->count && count < capacity; index++) {
        Article *article = &registry->items[index];
        if (strcmp(topic, "*") != 0 && strcmp(article->topic, topic) != 0) continue;
        if (strcmp(source, "*") != 0 && strcmp(article->source, source) != 0) continue;
        rows[count].article = *article;
        rows[count].score = dom_score(article, prefs_get(preferences, article->topic));
        count++;
    }
    qsort(rows, (size_t)count, sizeof(FeedRow), compare_rows);
    if (count > limit) count = limit;
    return count;
}
