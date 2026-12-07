#include "common.h"

int met_accuracy_bps(const Sample *samples, size_t count, const Model *model) {
    if (count == 0) {
        return 0;
    }
    int64_t correct = 0;
    for (size_t i = 0; i < count; i++) {
        const char *predicted = NULL;
        int64_t distance = 0;
        srch_nearest(model, samples[i].x, samples[i].y,
                     &predicted, &distance);
        if (predicted != NULL && strcmp(predicted, samples[i].label) == 0) {
            correct++;
        }
    }
    return (int)(correct * 10000 / (int64_t)count);
}

void met_print_result(FILE *out, const Result *result) {
    if (!result->ok) {
        fprintf(out, "ERR %s\n", result->error == NULL ? "INTERNAL" : result->error);
        return;
    }
    switch (result->kind) {
        case RK_REGISTER:
            fprintf(out, "REGISTER id=%s class=%s total=%zu\n",
                    result->id, result->label, result->total);
            break;
        case RK_UPDATE:
            fprintf(out, "UPDATE id=%s class=%s total=%zu\n",
                    result->id, result->label, result->total);
            break;
        case RK_REMOVE:
            fprintf(out, "REMOVE id=%s total=%zu\n", result->id, result->total);
            break;
        case RK_TRAIN:
            fprintf(out, "TRAIN classes=%zu samples=%zu accuracy_bps=%d\n",
                    result->classes, result->samples, result->accuracy_bps);
            break;
        case RK_PREDICT:
            fprintf(out, "PREDICT class=%s distance=%" PRId64 " centroids=%zu\n",
                    result->label, result->distance, result->centroids);
            break;
        case RK_ROLLBACK:
            fprintf(out, "ROLLBACK restored=%zu total=%zu trained=%d\n",
                    result->restored, result->total,
                    result->trained ? 1 : 0);
            break;
        case RK_LEADERBOARD:
            for (size_t i = 0; i < result->row_count; i++) {
                const ClassRow *row = &result->rows[i];
                fprintf(out, "LEADERBOARD rank=%zu class=%s count=%d "
                        "centroid=%" PRId64 ",%" PRId64 " spread=%" PRId64 "\n",
                        i + 1, row->label, row->count,
                        row->cx, row->cy, row->spread);
            }
            break;
        default:
            fprintf(out, "ERR INTERNAL\n");
            break;
    }
}
