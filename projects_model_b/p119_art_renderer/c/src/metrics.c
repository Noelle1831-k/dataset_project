#include "common.h"

int64_t met_score(const Layer *layer) {
    int64_t density = dom_density(layer);
    int64_t tone = layer->intensity;
    int64_t bonus = (layer->filter_total * 3) / 2;
    if (bonus > 2000) {
        bonus = 2000;
    }
    return (density * 3) / 4 + (tone * 2) / 5 + bonus;
}

void met_aggregate(const int64_t *values, int count, int64_t *mean, int64_t *median) {
    *mean = 0;
    *median = 0;
    if (count <= 0) {
        return;
    }
    int64_t ordered[MAX_LAYERS];
    int index = 0;
    while (index < count) {
        ordered[index] = values[index];
        index += 1;
    }
    index = 1;
    while (index < count) {
        int64_t key = ordered[index];
        int cursor = index - 1;
        while (cursor >= 0 && ordered[cursor] > key) {
            ordered[cursor + 1] = ordered[cursor];
            cursor -= 1;
        }
        ordered[cursor + 1] = key;
        index += 1;
    }
    int64_t total = 0;
    index = 0;
    while (index < count) {
        total += ordered[index];
        index += 1;
    }
    *mean = total / (int64_t)count;
    if (count % 2 == 1) {
        *median = ordered[count / 2];
    } else {
        *median = (ordered[count / 2 - 1] + ordered[count / 2]) / 2;
    }
}

void met_print_layer(const Layer *layer) {
    printf("OK LAYER id=%s cols=%lld rows=%lld palette=%lld strokes=%lld intensity=%lld "
           "filters=%lld score=%lld status=%s\n",
           layer->id, (long long)layer->cols, (long long)layer->rows,
           (long long)layer->palette, (long long)layer->strokes,
           (long long)layer->intensity, (long long)layer->filter_count,
           (long long)met_score(layer), layer->live ? "LIVE" : "ARCHIVED");
}

void met_print_rank_line(int position, const Layer *layer, int64_t value) {
    printf("RANK %d id=%s score=%lld\n", position, layer->id, (long long)value);
}

void met_print_rank_footer(int count, int64_t mean, int64_t median) {
    printf("OK RANK count=%d mean=%lld median=%lld\n", count, (long long)mean, (long long)median);
}

void met_print_stroke(const char *id, int64_t strokes, int64_t intensity) {
    printf("OK STROKE id=%s strokes=%lld intensity=%lld\n", id, (long long)strokes,
           (long long)intensity);
}
