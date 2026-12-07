#include "common.h"

int64_t met_percentile(const int64_t *values, int count, int pct) {
    int index = 0;
    if (count <= 0) {
        return 0;
    }
    index = (int)(((int64_t)count * pct) / 100);
    if (index >= count) {
        index = count - 1;
    }
    return values[index];
}

void met_summarize(const Registry *reg, int64_t *fields) {
    int64_t scores[REG_MAX];
    int count = 0;
    int index = 0;
    int j = 0;
    int64_t total = 0;
    int64_t days = 0;
    int64_t budget = 0;
    for (index = 0; index < reg->count; index++) {
        scores[count++] = reg->items[index].score;
    }
    for (index = 1; index < count; index++) {
        int64_t held = scores[index];
        j = index - 1;
        while (j >= 0 && scores[j] > held) {
            scores[j + 1] = scores[j];
            j--;
        }
        scores[j + 1] = held;
    }
    for (index = 0; index < count; index++) {
        total += scores[index];
    }
    fields[0] = count;
    fields[1] = reg_count_mode(reg, MODE_PLANNED);
    fields[2] = reg_count_mode(reg, MODE_PAST);
    reg_totals(reg, &days, &budget);
    fields[3] = days;
    fields[4] = budget;
    fields[5] = count > 0 ? total / count : 0;
    if (count % 2 == 1) {
        fields[6] = scores[count / 2];
    } else if (count > 0) {
        fields[6] = (scores[count / 2 - 1] + scores[count / 2]) / 2;
    } else {
        fields[6] = 0;
    }
    fields[7] = met_percentile(scores, count, 90);
    fields[8] = count > 0 ? scores[count - 1] : 0;
    fields[9] = count > 0 ? scores[0] : 0;
}

void met_render_report(const int64_t *fields, char *out, size_t cap) {
    snprintf(out, cap,
             "REPORT count=%" PRId64 " planned=%" PRId64 " past=%" PRId64
             " days_total=%" PRId64 " budget_total=%" PRId64 " score_mean=%" PRId64
             " score_median=%" PRId64 " score_p90=%" PRId64 " score_max=%" PRId64
             " score_min=%" PRId64,
             fields[0], fields[1], fields[2], fields[3], fields[4], fields[5],
             fields[6], fields[7], fields[8], fields[9]);
}

void met_render_row(const Trip *trip, char *out, size_t cap) {
    snprintf(out, cap,
             "ROW id=%s dest=%s days=%" PRId64 " budget=%" PRId64 " mode=%s score=%" PRId64,
             trip->id, trip->dest, trip->days, trip->budget,
             trip->mode == MODE_PAST ? "PAST" : "PLANNED", trip->score);
}
