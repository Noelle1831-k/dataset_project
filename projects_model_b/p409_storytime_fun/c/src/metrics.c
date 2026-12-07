#include "common.h"

int64_t met_score(const Story *story) {
    return dom_score(story);
}

void met_format_story(const Story *story, const char *prefix, char *out, size_t cap) {
    snprintf(out, cap, "%s id=%s title=%s theme=%s pages=%" PRId64
             " min_age=%" PRId64 " max_age=%" PRId64 " status=%s score=%" PRId64
             " ratings=%" PRId64, prefix, story->story_id, story->title, story->theme,
             story->pages, story->min_age, story->max_age, story->status,
             dom_score(story), story->rating_count);
}

void met_format_rank(int64_t position, const Story *story, char *out, size_t cap) {
    snprintf(out, cap, "RANK pos=%" PRId64 " id=%s score=%" PRId64
             " ratings=%" PRId64, position, story->story_id, dom_score(story),
             story->rating_count);
}

static int compare_i64(const void *left, const void *right) {
    int64_t a = *(const int64_t *)left;
    int64_t b = *(const int64_t *)right;
    if (a < b) return -1;
    if (a > b) return 1;
    return 0;
}

void met_report(const Registry *registry, char *out, size_t cap) {
    int64_t pages[MAX_STORIES];
    int64_t total = 0;
    int64_t draft = 0, published = 0, archived = 0, rated = 0;
    int64_t stars = 0, ratings = 0;
    const char *themes[] = {"castle", "fable", "forest", "ocean", "space"};
    int theme_counts[5] = {0, 0, 0, 0, 0};
    for (int i = 0; i < registry->count; i++) {
        const Story *story = &registry->items[i];
        pages[i] = story->pages;
        total += story->pages;
        stars += story->rating_total;
        ratings += story->rating_count;
        if (story->rating_count > 0) rated++;
        if (strcmp(story->status, "draft") == 0) draft++;
        if (strcmp(story->status, "published") == 0) published++;
        if (strcmp(story->status, "archived") == 0) archived++;
        for (int t = 0; t < 5; t++) {
            if (strcmp(story->theme, themes[t]) == 0) theme_counts[t]++;
        }
    }
    qsort(pages, (size_t)registry->count, sizeof(int64_t), compare_i64);
    int64_t median = registry->count == 0 ? 0 : pages[(registry->count - 1) / 2];
    int64_t p90 = registry->count == 0 ? 0
        : pages[(int64_t)(registry->count - 1) * 90 / 100];
    const char *top = "-";
    if (registry->count > 0) {
        int best = 0;
        for (int t = 1; t < 5; t++) {
            if (theme_counts[t] > theme_counts[best]
                || (theme_counts[t] == theme_counts[best]
                    && strcmp(themes[t], themes[best]) < 0)) {
                best = t;
            }
        }
        top = themes[best];
    }
    int64_t rating_mean = ratings == 0 ? 0 : stars * 10000 / ratings;
    int64_t pages_mean = registry->count == 0 ? 0 : total / registry->count;
    snprintf(out, cap, "REPORT active=%d draft=%" PRId64 " published=%" PRId64
             " archived=%" PRId64 " rated=%" PRId64 " pages_total=%" PRId64
             " pages_mean=%" PRId64 " pages_median=%" PRId64 " pages_p90=%" PRId64
             " rating_mean=%" PRId64 " top_theme=%s", registry->count, draft,
             published, archived, rated, total, pages_mean, median, p90,
             rating_mean, top);
}
