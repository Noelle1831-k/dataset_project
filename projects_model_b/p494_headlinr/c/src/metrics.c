#include "common.h"

static int compare_quality(const void *left_raw, const void *right_raw) {
    int64_t left = *(const int64_t *)left_raw;
    int64_t right = *(const int64_t *)right_raw;
    return left < right ? -1 : (left > right ? 1 : 0);
}

void met_compute(Registry *registry, Metrics *metrics) {
    memset(metrics, 0, sizeof(*metrics));
    strcpy(metrics->top, "-");
    if (registry->count == 0) return;
    int64_t qualities[MAX_ARTICLES];
    char topics[MAX_ARTICLES][TEXT_LEN];
    char sources[MAX_ARTICLES][TEXT_LEN];
    int topic_count = 0, source_count = 0;
    int64_t total = 0;
    for (int index = 0; index < registry->count; index++) {
        Article *article = &registry->items[index];
        qualities[index] = article->quality;
        total += article->quality;
        metrics->words += article->length;
        int seen = 0;
        for (int prior = 0; prior < topic_count; prior++) {
            if (strcmp(topics[prior], article->topic) == 0) seen = 1;
        }
        if (!seen && topic_count < MAX_ARTICLES) strcpy(topics[topic_count++], article->topic);
        seen = 0;
        for (int prior = 0; prior < source_count; prior++) {
            if (strcmp(sources[prior], article->source) == 0) seen = 1;
        }
        if (!seen && source_count < MAX_ARTICLES) strcpy(sources[source_count++], article->source);
    }
    qsort(qualities, (size_t)registry->count, sizeof(int64_t), compare_quality);
    int count = registry->count;
    metrics->articles = count;
    metrics->topics = topic_count;
    metrics->sources = source_count;
    metrics->mean = total / count;
    metrics->median = (count % 2) ? qualities[count / 2]
        : (qualities[count / 2 - 1] + qualities[count / 2]) / 2;
    int rank = (90 * count + 99) / 100 - 1;
    if (rank < 0) rank = 0;
    metrics->p90 = qualities[rank];
    int best_count = -1;
    for (int index = 0; index < topic_count; index++) {
        int frequency = 0;
        for (int item = 0; item < registry->count; item++) {
            if (strcmp(registry->items[item].topic, topics[index]) == 0) frequency++;
        }
        if (frequency > best_count || (frequency == best_count && strcmp(topics[index], metrics->top) < 0)) {
            best_count = frequency;
            strcpy(metrics->top, topics[index]);
        }
    }
}

int64_t met_best(Registry *registry, Preferences *preferences) {
    int64_t best = 0;
    for (int index = 0; index < registry->count; index++) {
        Article *article = &registry->items[index];
        int64_t score = dom_score(article, prefs_get(preferences, article->topic));
        if (score > best) best = score;
    }
    return best;
}

void met_format(const Metrics *metrics, int64_t best, char *output, size_t capacity) {
    snprintf(output, capacity,
             "REPORT articles=%lld topics=%lld sources=%lld mean=%lld median=%lld "
             "p90=%lld top=%s words=%lld best=%lld",
             (long long)metrics->articles, (long long)metrics->topics,
             (long long)metrics->sources, (long long)metrics->mean,
             (long long)metrics->median, (long long)metrics->p90, metrics->top,
             (long long)metrics->words, (long long)best);
}
