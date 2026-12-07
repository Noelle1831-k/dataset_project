#include "app.h"

static int compare_tag_count(const void *left, const void *right) {
    const TagCount *first = (const TagCount *)left;
    const TagCount *second = (const TagCount *)right;
    if (first->count != second->count) {
        if (first->count > second->count) {
            return -1;
        }
        return 1;
    }
    return strcmp(first->tag, second->tag);
}

static int find_tag(const StatsReport *report, const char *tag) {
    for (int index = 0; index < report->tag_count; index += 1) {
        if (strcmp(report->tags[index].tag, tag) == 0) {
            return index;
        }
    }
    return -1;
}

static int record_tag(StatsReport *report, const char *tag) {
    int position = find_tag(report, tag);
    if (position >= 0) {
        report->tags[position].count += 1;
        return 1;
    }
    if (report->tag_count >= report->tag_capacity) {
        int next_capacity = report->tag_capacity * 2;
        TagCount *next = realloc(report->tags,
                                 (size_t)next_capacity * sizeof(TagCount));
        if (next == NULL) {
            return 0;
        }
        report->tags = next;
        report->tag_capacity = next_capacity;
    }
    strcpy(report->tags[report->tag_count].tag, tag);
    report->tags[report->tag_count].count = 1;
    report->tag_count += 1;
    return 1;
}

void summarize(const Store *store, const char *category, StatsReport *report) {
    memset(report, 0, sizeof(StatsReport));
    report->tag_capacity = 8;
    report->tags = calloc((size_t)report->tag_capacity, sizeof(TagCount));
    if (report->tags == NULL) {
        report->tag_capacity = 0;
    }
    int matched = 0;
    Asset **selected = filter_assets(store, category, "*", &matched);
    if (selected == NULL) {
        return;
    }
    int seen = 0;
    for (int index = 0; index < matched; index += 1) {
        const Asset *asset = selected[index];
        report->total += asset->weight;
        if (seen == 0 || asset->weight < report->minimum) {
            report->minimum = asset->weight;
        }
        if (seen == 0 || asset->weight > report->maximum) {
            report->maximum = asset->weight;
        }
        seen += 1;
        for (int slot = 0; slot < asset->tag_count; slot += 1) {
            record_tag(report, asset->tags[slot]);
        }
    }
    report->count = matched;
    if (matched > 0) {
        report->mean = report->total / matched;
    }
    if (report->tag_count > 1) {
        qsort(report->tags, (size_t)report->tag_count, sizeof(TagCount),
              compare_tag_count);
    }
    free(selected);
}

void stats_free(StatsReport *report) {
    free(report->tags);
    report->tags = NULL;
    report->tag_count = 0;
    report->tag_capacity = 0;
}

void print_stats(const Store *store, const char *category) {
    StatsReport report;
    summarize(store, category, &report);
    printf("OK STATS %d %d %d %d %d\n", report.count, report.total,
           report.mean, report.minimum, report.maximum);
    for (int index = 0; index < report.tag_count; index += 1) {
        printf("TAGCOUNT %s %d\n", report.tags[index].tag,
               report.tags[index].count);
    }
    stats_free(&report);
}
