#include "common.h"

static int met_compare_score(const void *left, const void *right)
{
    int64_t a = *(const int64_t *)left;
    int64_t b = *(const int64_t *)right;
    if (a < b) {
        return -1;
    }
    if (a > b) {
        return 1;
    }
    return 0;
}

int met_alert_count(const Registry *registry)
{
    return reg_alert_count(registry);
}

Summary met_summary(const Registry *registry)
{
    Summary values;
    int64_t scores[MAX_ASSETS];
    int count = 0;
    int index;
    int safe = 0;
    int watch = 0;
    int alert = 0;
    int64_t total_score = 0;
    memset(&values, 0, sizeof(values));
    values.total = reg_count(registry);
    reg_state_counts(registry, &safe, &watch, &alert);
    values.safe = safe;
    values.watch = watch;
    values.alert = alert;
    if (values.total == 0) {
        return values;
    }
    for (index = 0; index < MAX_ASSETS; index += 1) {
        if (registry->slots[index].active) {
            scores[count] = dom_risk(&registry->slots[index].asset);
            count += 1;
        }
    }
    qsort(scores, (size_t)count, sizeof(int64_t), met_compare_score);
    for (index = 0; index < count; index += 1) {
        total_score += scores[index];
    }
    values.mean = total_score / values.total;
    values.median = scores[values.total / 2];
    index = count;
    {
        int64_t point = (90 * values.total + 99) / 100 - 1;
        if (point < 0) {
            point = 0;
        }
        if (point >= values.total) {
            point = values.total - 1;
        }
        values.p90 = scores[point];
    }
    values.maximum = scores[count - 1];
    return values;
}

void met_format_summary(const Registry *registry, char out[], size_t cap)
{
    Summary values = met_summary(registry);
    snprintf(out, cap,
             "SUMMARY total=%" PRId64 " safe=%" PRId64 " watch=%" PRId64
             " alert=%" PRId64 " mean=%" PRId64 " median=%" PRId64
             " p90=%" PRId64 " max=%" PRId64,
             values.total, values.safe, values.watch, values.alert,
             values.mean, values.median, values.p90, values.maximum);
}

void met_format_asset(const Asset *asset, char out[], size_t cap)
{
    char status[STATUS_MAX];
    dom_status_of(asset, status);
    snprintf(out, cap, "ASSET id=%s kind=%s risk=%" PRId64 " status=%s",
             asset->asset_id, asset->kind, dom_risk(asset), status);
}

void met_format_rank(int64_t rank, const Asset *asset, char out[], size_t cap)
{
    char status[STATUS_MAX];
    dom_status_of(asset, status);
    snprintf(out, cap, "RANK rank=%" PRId64 " id=%s risk=%" PRId64 " status=%s",
             rank, asset->asset_id, dom_risk(asset), status);
}

void met_format_report(const Asset *asset, char out[], size_t cap)
{
    char status[STATUS_MAX];
    dom_status_of(asset, status);
    snprintf(out, cap,
             "REPORT id=%s kind=%s criticality=%" PRId64 " exposure=%" PRId64
             " threat=%" PRId64 " risk=%" PRId64 " status=%s",
             asset->asset_id, asset->kind, asset->criticality, asset->exposure,
             asset->threat, dom_risk(asset), status);
}
