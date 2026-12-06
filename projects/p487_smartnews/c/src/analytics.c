#include "app.h"

int integer_mean(int total, int count) {
    if (count <= 0) {
        return 0;
    }
    return total / count;
}

const char *pick_top(char **keys, int *counts, int count) {
    if (count <= 0) {
        return "-";
    }
    int best = 0;
    int slot = 1;
    while (slot < count) {
        if (counts[slot] > counts[best]) {
            best = slot;
        } else if (counts[slot] == counts[best] && strcmp(keys[slot], keys[best]) < 0) {
            best = slot;
        }
        slot += 1;
    }
    return keys[best];
}

static int quality_total(const Catalog *catalog) {
    int total = 0;
    int i = 0;
    while (i < catalog->article_count) {
        total += catalog->articles[i].quality;
        i += 1;
    }
    return total;
}

static int fresh_total(const Catalog *catalog) {
    int total = 0;
    int i = 0;
    while (i < catalog->article_count) {
        total += catalog->articles[i].freshness;
        i += 1;
    }
    return total;
}

void format_stats(const Catalog *catalog, char *out, size_t out_size) {
    char *topic_keys[MAX_ARTICLES];
    int topic_counts[MAX_ARTICLES];
    char *author_keys[MAX_ARTICLES];
    int author_counts[MAX_ARTICLES];
    int topic_total = count_by_topic(catalog, topic_keys, topic_counts, MAX_ARTICLES);
    int author_total = count_by_author(catalog, author_keys, author_counts, MAX_ARTICLES);
    int count = catalog->article_count;
    int avg_quality = integer_mean(quality_total(catalog), count);
    int avg_fresh = integer_mean(fresh_total(catalog), count);
    const char *top_topic = "-";
    const char *top_author = "-";
    if (count > 0) {
        top_topic = pick_top(topic_keys, topic_counts, topic_total);
        top_author = pick_top(author_keys, author_counts, author_total);
    }
    snprintf(
        out,
        out_size,
        "STATS articles=%d topics=%d authors=%d prefs=%d reads=%d avg_quality=%d avg_fresh=%d top_topic=%s top_author=%s",
        count,
        topic_total,
        author_total,
        catalog->pref_count,
        total_reads(catalog),
        avg_quality,
        avg_fresh,
        top_topic,
        top_author);
}
