#include "app.h"

void format_rank_row(const Exercise *item, char *result, size_t size) {
    snprintf(result, size, "%d %d %d %d %d", item->id, item->attempts,
             item->correct, accuracy_bp(item), item->difficulty);
}

void format_stats(const Store *store, char *result, size_t size) {
    long long attempts = 0;
    long long correct = 0;
    long long difficultySum = 0;
    int index = 0;
    while (index < store->count) {
        const Exercise *item = &store->items[index];
        attempts += item->attempts;
        correct += item->correct;
        difficultySum += item->difficulty;
        index += 1;
    }
    long long accuracy = 0;
    if (attempts > 0) {
        accuracy = (correct * 10000) / attempts;
    }
    long long average = 0;
    if (store->count > 0) {
        average = (difficultySum * 100) / store->count;
    }
    snprintf(result, size,
             "STATS exercises=%d attempts=%lld correct=%lld accuracy_bp=%lld avg_diff_cx=%lld",
             store->count, attempts, correct, accuracy, average);
}
