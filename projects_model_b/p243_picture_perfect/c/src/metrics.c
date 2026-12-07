#include "common.h"

static int compare_i64(const void *left, const void *right) {
    const int64_t a = *(const int64_t *)left;
    const int64_t b = *(const int64_t *)right;
    return (a > b) - (a < b);
}

int64_t met_mean(const int64_t *values, int count) {
    if (count <= 0) {
        return 0;
    }
    int64_t total = 0;
    for (int i = 0; i < count; ++i) {
        total += values[i];
    }
    return total / count;
}

int64_t met_median(const int64_t *values, int count) {
    if (count <= 0) {
        return 0;
    }
    return values[(count - 1) / 2];
}

int64_t met_percentile(const int64_t *values, int count, int percent) {
    if (count <= 0) {
        return 0;
    }
    int64_t rank = ((int64_t)percent * count + 99) / 100 - 1;
    if (rank < 0) {
        rank = 0;
    }
    if (rank >= count) {
        rank = count - 1;
    }
    return values[rank];
}

void met_aggregate(const Registry *reg, Aggregate *agg) {
    int64_t values[MAX_PIECES];
    int count = 0;
    for (int id = 1; id < ID_LIMIT; ++id) {
        const Piece *piece = reg->by_id[id];
        if (piece != NULL && piece->placed) {
            values[count] = piece->fit;
            count += 1;
        }
    }
    qsort(values, (size_t)count, sizeof(int64_t), compare_i64);
    reg_counters(reg, &agg->pieces, &agg->placed, &agg->idle);
    agg->mean = met_mean(values, count);
    agg->median = met_median(values, count);
    agg->p90 = met_percentile(values, count, 90);
    agg->best = count > 0 ? values[count - 1] : 0;
    agg->best_id = 0;
    agg->perfect = 0;
    for (int id = 1; id < ID_LIMIT; ++id) {
        const Piece *piece = reg->by_id[id];
        if (piece == NULL || !piece->placed) {
            continue;
        }
        if (agg->best_id == 0 && piece->fit == agg->best) {
            agg->best_id = piece->id;
        }
        if (piece->fit == 100) {
            agg->perfect += 1;
        }
    }
}

void met_render_register(const OpsResult *result, char *buf, size_t cap) {
    snprintf(buf, cap, "OK REGISTER id=%" PRId64 " slot=%" PRId64 ",%" PRId64,
             result->id, result->row, result->col);
}

void met_render_status(const OpsResult *result, char *buf, size_t cap) {
    snprintf(buf, cap, "OK %s id=%" PRId64 " rot=%" PRId64 " fit=%" PRId64 " grade=%" PRId64,
             result->kind, result->id, result->rot, result->fit, result->grade);
}

void met_render_remove(const OpsResult *result, char *buf, size_t cap) {
    snprintf(buf, cap, "OK REMOVE id=%" PRId64, result->id);
}

void met_render_rollback(const OpsResult *result, char *buf, size_t cap) {
    snprintf(buf, cap, "OK ROLLBACK applied=%" PRId64 " remaining=%" PRId64,
             result->applied, result->remaining);
}

void met_print_filter(Piece **pieces, int count) {
    printf("FILTER count=%d\n", count);
    for (int i = 0; i < count; ++i) {
        const Piece *piece = pieces[i];
        printf("PIECE id=%" PRId64 " slot=%" PRId64 ",%" PRId64 " rot=%" PRId64
               " state=%s fit=%" PRId64 "\n",
               piece->id, piece->row, piece->col, piece->rot,
               piece->placed ? "placed" : "idle", piece->fit);
    }
    printf("END\n");
}

void met_print_report(const Aggregate *agg) {
    printf("REPORT pieces=%" PRId64 " placed=%" PRId64 " idle=%" PRId64
           " mean=%" PRId64 " median=%" PRId64 " p90=%" PRId64
           " best=%" PRId64 " best_id=%" PRId64 " perfect=%" PRId64 "\n",
           agg->pieces, agg->placed, agg->idle, agg->mean, agg->median,
           agg->p90, agg->best, agg->best_id, agg->perfect);
}

void met_render_error(StatusCode status, char *buf, size_t cap) {
    snprintf(buf, cap, "ERR %s", lex_status_name(status));
}
