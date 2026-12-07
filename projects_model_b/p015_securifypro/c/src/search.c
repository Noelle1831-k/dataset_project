#include "common.h"

static int srch_compare_id(const void *left, const void *right)
{
    const Asset *a = (const Asset *)left;
    const Asset *b = (const Asset *)right;
    return strcmp(a->asset_id, b->asset_id);
}

static int srch_compare_rank(const void *left, const void *right)
{
    const Asset *a = (const Asset *)left;
    const Asset *b = (const Asset *)right;
    int64_t risk_a = dom_risk(a);
    int64_t risk_b = dom_risk(b);
    if (risk_a != risk_b) {
        return risk_a > risk_b ? -1 : 1;
    }
    return strcmp(a->asset_id, b->asset_id);
}

int srch_filter_print(const Registry *registry, const char *kind, const char *status,
                      bool has_min, int64_t minimum, bool has_max, int64_t maximum)
{
    Asset selected[MAX_ASSETS];
    int count = 0;
    int index;
    for (index = 0; index < MAX_ASSETS; index += 1) {
        const Asset *asset;
        char current_status[STATUS_MAX];
        int64_t score;
        if (!registry->slots[index].active) {
            continue;
        }
        asset = &registry->slots[index].asset;
        if (kind != NULL && strcmp(asset->kind, kind) != 0) {
            continue;
        }
        dom_status_of(asset, current_status);
        if (status != NULL && strcmp(current_status, status) != 0) {
            continue;
        }
        score = dom_risk(asset);
        if (has_min && score < minimum) {
            continue;
        }
        if (has_max && score >= maximum) {
            continue;
        }
        selected[count] = *asset;
        count += 1;
    }
    qsort(selected, (size_t)count, sizeof(Asset), srch_compare_id);
    printf("FILTER count=%d\n", count);
    for (index = 0; index < count; index += 1) {
        char line[256];
        met_format_asset(&selected[index], line, sizeof(line));
        printf("%s\n", line);
    }
    return count;
}

int srch_leaderboard_print(const Registry *registry, int64_t limit)
{
    Asset ranked[MAX_ASSETS];
    int count = 0;
    int index;
    int shown;
    for (index = 0; index < MAX_ASSETS; index += 1) {
        if (registry->slots[index].active) {
            ranked[count] = registry->slots[index].asset;
            count += 1;
        }
    }
    qsort(ranked, (size_t)count, sizeof(Asset), srch_compare_rank);
    shown = (int)limit;
    if (shown > count) {
        shown = count;
    }
    printf("LEADERBOARD k=%" PRId64 "\n", limit);
    for (index = 0; index < shown; index += 1) {
        char line[256];
        met_format_rank((int64_t)(index + 1), &ranked[index], line, sizeof(line));
        printf("%s\n", line);
    }
    return shown;
}

void srch_risk_extremes(const Registry *registry, int64_t *minimum, int64_t *maximum)
{
    int index;
    bool first = true;
    *minimum = 0;
    *maximum = 0;
    for (index = 0; index < MAX_ASSETS; index += 1) {
        int64_t score;
        if (!registry->slots[index].active) {
            continue;
        }
        score = dom_risk(&registry->slots[index].asset);
        if (first) {
            *minimum = score;
            *maximum = score;
            first = false;
        } else {
            if (score < *minimum) {
                *minimum = score;
            }
            if (score > *maximum) {
                *maximum = score;
            }
        }
    }
}
