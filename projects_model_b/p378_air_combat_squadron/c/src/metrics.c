#include "common.h"

static int met_compare_i64(const void *left, const void *right) {
    int64_t a = *(const int64_t *)left;
    int64_t b = *(const int64_t *)right;
    return (a > b) - (a < b);
}

Summary met_summarize(int64_t *values, int count) {
    Summary result = {0, 0, 0, 0, 0};
    result.count = count;
    if (count == 0) return result;
    qsort(values, (size_t)count, sizeof(int64_t), met_compare_i64);
    for (int index = 0; index < count; index++) result.total += values[index];
    result.mean = result.total / count;
    if (count % 2 == 1) {
        result.median = values[count / 2];
    } else {
        result.median = (values[count / 2 - 1] + values[count / 2]) / 2;
    }
    int p90 = (9 * count + 9) / 10 - 1;
    result.p90 = values[p90];
    return result;
}

const char *met_status_code(StatusCode status) {
    switch (status) {
    case ST_SYNTAX: return "SYNTAX";
    case ST_BAD_ARG: return "ARG";
    case ST_NOT_FOUND: return "NOT_FOUND";
    case ST_DUP: return "DUP";
    case ST_FUEL: return "FUEL";
    case ST_AMMO: return "AMMO";
    case ST_DOWN: return "DOWN";
    case ST_ROLLBACK: return "ROLLBACK";
    case ST_UNKNOWN: return "UNKNOWN";
    default: return "ARG";
    }
}

void met_report(Registry *reg) {
    int64_t scores[MAX_UNITS];
    int64_t counts[3] = {0, 0, 0};
    reg_counts(reg, counts);
    int64_t sorties = 0;
    int count = 0;
    int64_t best = -1;
    const char *top = "NONE";
    for (int index = 0; index < reg->count; index++) {
        Unit *unit = &reg->units[index];
        scores[count++] = unit->score;
        sorties += unit->sorties;
        if (unit->score > best || (unit->score == best
            && (strcmp(top, "NONE") == 0 || strcmp(unit->ident, top) < 0))) {
            best = unit->score;
            top = unit->ident;
        }
    }
    Summary stats = met_summarize(scores, count);
    printf("REPORT units=%" PRId64 " active=%" PRId64 " damaged=%" PRId64
        " down=%" PRId64 " total_score=%" PRId64 " mean=%" PRId64
        " median=%" PRId64 " p90=%" PRId64 " sorties=%" PRId64
        " ops=%" PRId64 " top=%s\n", stats.count, counts[0], counts[1], counts[2],
        stats.total, stats.mean, stats.median, stats.p90, sorties,
        reg->operations, top);
}
