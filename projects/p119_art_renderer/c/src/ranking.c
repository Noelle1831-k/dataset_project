#include "app.h"

int compute_score(const Layer *layer, const Metrics *metrics) {
    int mean = metrics->count > 0 ? metrics->total / metrics->count : 0;
    int spread = metrics->high - metrics->low;
    int score = mean * 2;
    score += ink_bps(metrics) / 50;
    score += layer->texture / 20;
    score += layer->stroke * 3;
    score += spread / 8;
    score += layer->edits;
    return score;
}

static int rank_cmp(const void *left, const void *right) {
    const RankEntry *a = (const RankEntry *)left;
    const RankEntry *b = (const RankEntry *)right;
    if (a->score != b->score) {
        return b->score - a->score;
    }
    return strcmp(a->lid, b->lid);
}

void handle_rank(Store *store, char *args[], int argc, OutBuf *out) {
    int limit = 0;
    int index = 0;
    int position = 1;
    const char *code = NULL;
    RankEntry entries[MAX_LAYERS];
    int total = 0;
    if (argc != 1) {
        out_err(out, "ARGS");
        return;
    }
    code = parse_in_range(args[0], 1, 1000, &limit);
    if (code != NULL) {
        out_err(out, code);
        return;
    }
    for (index = 0; index < store->count; index += 1) {
        Metrics metrics;
        scan_layer(&store->layers[index], &metrics);
        entries[total].score = compute_score(&store->layers[index], &metrics);
        strncpy(entries[total].lid, store->layers[index].lid, MAX_ID_BUF - 1);
        entries[total].lid[MAX_ID_BUF - 1] = '\0';
        total += 1;
    }
    if (total == 0) {
        out_add(out, "RANK_EMPTY");
        return;
    }
    qsort(entries, (size_t)total, sizeof(RankEntry), rank_cmp);
    for (index = 0; index < total; index += 1) {
        if (position > limit) {
            break;
        }
        out_addf(out, "RANK %d %s %d", position, entries[index].lid, entries[index].score);
        position += 1;
    }
}
