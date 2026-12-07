#include "common.h"

int met_render_row(const Trip *trip, char *out, size_t cap) {
    return snprintf(out, cap,
        "ROW id=%s dest=%s year=%" PRId64 " status=%s days=%" PRId64 " cost=%" PRId64
        " rating=%" PRId64 " activity=%s photos=%" PRId64,
        trip->id, trip->dest, trip->year, dom_status(trip), trip->days, trip->cost,
        trip->rating, trip->activity, trip->photos);
}

int met_render_rank(int rank, const Trip *trip, const char *metric, char *out, size_t cap) {
    int64_t value = strcmp(metric, "rating") == 0 ? trip->rating
                  : strcmp(metric, "cost") == 0 ? trip->cost
                  : strcmp(metric, "days") == 0 ? trip->days : trip->photos;
    return snprintf(out, cap, "RANK rank=%d id=%s %s=%" PRId64, rank, trip->id, metric, value);
}

static int rating_compare(const void *left, const void *right) {
    int64_t a = *(const int64_t *)left;
    int64_t b = *(const int64_t *)right;
    return (a > b) - (a < b);
}

StatusCode met_report(const Trip *trips, int count, const Field *fields, int field_count,
                      char *out, size_t cap) {
    int i;
    const Field *field;
    const char *scope = "all";
    int64_t ratings[REGISTRY_CAP];
    int selected = 0;
    int64_t total_days = 0, total_cost = 0, total_rating = 0;
    int64_t median, p90, outliers = 0;
    for (i = 0; i < field_count; i++) if (strcmp(fields[i].key, "scope") != 0) return ST_BAD_ARG;
    field = lex_find(fields, field_count, "scope");
    if (field != NULL) scope = field->value;
    if (strcmp(scope, "all") != 0 && strcmp(scope, "past") != 0 && strcmp(scope, "future") != 0) return ST_BAD_ARG;
    for (i = 0; i < count; i++) {
        const Trip *trip = &trips[i];
        if (strcmp(scope, "all") != 0 && strcmp(dom_status(trip), scope) != 0) continue;
        ratings[selected++] = trip->rating;
        total_days += trip->days;
        total_cost += trip->cost;
        if (trip->rating >= 9000) outliers++;
    }
    qsort(ratings, (size_t)selected, sizeof(int64_t), rating_compare);
    for (i = 0; i < selected; i++) total_rating += ratings[i];
    median = selected ? ratings[(selected - 1) / 2] : 0;
    p90 = selected ? ratings[(9 * selected + 9) / 10 - 1] : 0;
    snprintf(out, cap,
        "REPORT scope=%s count=%d total_days=%" PRId64 " total_cost=%" PRId64
        " avg_rating=%" PRId64 " median_rating=%" PRId64 " p90_rating=%" PRId64 " outliers=%" PRId64,
        scope, selected, total_days, total_cost,
        selected ? total_rating / selected : 0, median, p90, outliers);
    return ST_OK;
}
