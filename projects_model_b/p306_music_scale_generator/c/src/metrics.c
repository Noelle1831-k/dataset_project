#include "common.h"

static int int_compare(const void *left, const void *right) {
    int a = *(const int *)left;
    int b = *(const int *)right;
    return (a > b) - (a < b);
}

void met_summarize(const ScaleEntity *entities, int count, MetricsStats *stats) {
    memset(stats, 0, sizeof(*stats));
    stats->count = count;
    if (count <= 0) {
        return;
    }
    int spans[MAX_ENTITIES];
    for (int index = 0; index < count; index++) {
        spans[index] = dom_span(&entities[index]);
    }
    qsort(spans, (size_t)count, sizeof(int), int_compare);
    int total = 0;
    for (int index = 0; index < count; index++) {
        total += spans[index];
    }
    stats->mean = total / count;
    stats->median = spans[(count - 1) / 2];
    int percentile_index = (90 * count + 99) / 100 - 1;
    if (percentile_index < 0) {
        percentile_index = 0;
    }
    if (percentile_index >= count) {
        percentile_index = count - 1;
    }
    stats->p90 = spans[percentile_index];
    for (int index = 0; index < count; index++) {
        if (abs(spans[index] - stats->mean) > 3) {
            stats->outliers++;
        }
    }
}

static void print_scale_row(const ScaleEntity *entity) {
    printf("SCALE id=%s root=%s scale=%s notes=%d span=%d tempo=%d shift=%" PRId64 "\n",
           entity->id, dom_root_name(entity->root), entity->scale,
           dom_note_count(entity->scale), dom_span(entity), entity->tempo, entity->shift);
}

void met_print_operation(const OpsResult *result) {
    const ScaleEntity *entity = &result->entity;
    if (strcmp(result->action, "CREATED") == 0) {
        printf("OK CREATED id=%s root=%s scale=%s notes=%d span=%d tempo=%d\n",
               entity->id, dom_root_name(entity->root), entity->scale,
               dom_note_count(entity->scale), dom_span(entity), entity->tempo);
    } else if (strcmp(result->action, "TRANSPOSED") == 0) {
        printf("OK TRANSPOSED id=%s root=%s by=%d shift=%" PRId64 " span=%d\n",
               entity->id, dom_root_name(entity->root), result->by,
               entity->shift, dom_span(entity));
    } else if (strcmp(result->action, "REMOVED") == 0) {
        printf("OK REMOVED id=%s remaining=%d\n", entity->id, result->remaining);
    } else if (strcmp(result->action, "ROLLBACK") == 0) {
        printf("OK ROLLBACK steps=%d entities=%d\n", result->steps, result->entity_count);
    }
}

void met_print_filter(const ScaleEntity *entities, int count) {
    printf("OK FILTER count=%d\n", count);
    for (int index = 0; index < count; index++) {
        print_scale_row(&entities[index]);
    }
}

void met_print_leaderboard(const RankResult *ranked) {
    MetricsStats stats;
    met_summarize(ranked->items, ranked->count, &stats);
    printf("OK LEADERBOARD count=%d limit=%d\n", stats.count, ranked->limit);
    for (int index = 0; index < ranked->top_count; index++) {
        const ScaleEntity *entity = &ranked->items[index];
        printf("RANK position=%d id=%s score=%" PRId64 " span=%d notes=%d tempo=%d\n",
               index + 1, entity->id, dom_score(entity), dom_span(entity),
               dom_note_count(entity->scale), entity->tempo);
    }
    printf("SUMMARY count=%d mean_span=%d median_span=%d p90_span=%d outliers=%d\n",
           stats.count, stats.mean, stats.median, stats.p90, stats.outliers);
}

void met_print_inspect(const ScaleEntity *entity) {
    int notes[12];
    int note_count = dom_notes(entity->root, entity->scale, notes);
    MetricsStats stats;
    met_summarize(entity, 1, &stats);
    printf("OK INSPECT id=%s\n", entity->id);
    printf("ROOT note=%s pitch=%d scale=%s tempo=%d\n",
           dom_root_name(entity->root), entity->root, entity->scale, entity->tempo);
    printf("NOTES count=%d span=%d values=", note_count, dom_span(entity));
    for (int index = 0; index < note_count; index++) {
        printf("%s%d", index == 0 ? "" : ",", notes[index]);
    }
    printf("\nPROFILE shift=%" PRId64 " score=%" PRId64 "\n",
           entity->shift, dom_score(entity));
    printf("STATS mean=%d median=%d p90=%d outliers=%d\n",
           stats.mean, stats.median, stats.p90, stats.outliers);
}

const char *err_name(StatusCode status) {
    switch (status) {
        case ST_BAD_ARG: return "ARG";
        case ST_SYNTAX: return "SYNTAX";
        case ST_RANGE: return "RANGE";
        case ST_DUPLICATE: return "DUPLICATE";
        case ST_NOT_FOUND: return "NOT_FOUND";
        case ST_HISTORY: return "HISTORY";
        case ST_EMPTY: return "EMPTY";
        case ST_FULL: return "FULL";
        default: return "INTERNAL";
    }
}
