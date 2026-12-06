#include "app.h"

static ClassMetric *find_metric(MetricList *metrics, int label) {
    for (int i = 0; i < metrics->count; i += 1) {
        if (metrics->items[i].label == label) {
            return &metrics->items[i];
        }
    }
    return NULL;
}

void analytics_evaluate(const Dataset *dataset) {
    SampleList rows;
    store_sample_list(dataset, &rows);
    MetricList metrics;
    metrics.count = 0;
    int classes[MAX_CLASSES];
    int used = store_used_classes(dataset, classes);
    for (int i = 0; i < used; i += 1) {
        ClassMetric *metric = &metrics.items[metrics.count];
        memset(metric, 0, sizeof(ClassMetric));
        metric->label = classes[i];
        metrics.count += 1;
    }
    int correct = 0;
    for (int i = 0; i < rows.count; i += 1) {
        const Sample *sample = rows.items[i];
        NeighborList selected;
        query_select(dataset, sample->features, sample->id, &selected);
        if (selected.count == 0) {
            continue;
        }
        VoteResult prediction = query_vote(&selected);
        ClassMetric *metric = find_metric(&metrics, sample->label);
        if (metric == NULL) {
            continue;
        }
        metric->support += 1;
        metric->mean_distance += prediction.mean_distance;
        if (prediction.label == sample->label) {
            metric->correct += 1;
            correct += 1;
        }
    }
    int total = rows.count;
    int accuracy = total > 0 ? correct * 10000 / total : 0;
    printf("EVAL %s %d %d %d\n", dataset->id, correct, total, accuracy);
    for (int i = 0; i < metrics.count; i += 1) {
        ClassMetric *metric = &metrics.items[i];
        metric->precision = metric->support > 0 ? metric->correct * 10000 / metric->support : 0;
        metric->mean_distance = metric->support > 0 ? metric->mean_distance / metric->support : 0;
    }
    rank_metrics(&metrics);
    for (int i = 0; i < metrics.count; i += 1) {
        ClassMetric *metric = &metrics.items[i];
        printf("CLASS %d %d %d %d %lld\n", metric->label, metric->support,
               metric->correct, metric->precision, metric->mean_distance);
    }
}
