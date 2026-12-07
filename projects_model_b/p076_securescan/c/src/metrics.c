#include "common.h"

static void sort_ascending(int64_t *values, int count)
{
    for (int i = 1; i < count; i += 1) {
        int64_t current = values[i];
        int j = i - 1;
        while (j >= 0 && values[j] > current) {
            values[j + 1] = values[j];
            j -= 1;
        }
        values[j + 1] = current;
    }
}

static int64_t median_risk(const int64_t *values, int count)
{
    if (count == 0) {
        return 0;
    }
    int middle = count / 2;
    if (count % 2 == 1) {
        return values[middle];
    }
    return (values[middle - 1] + values[middle]) / 2;
}

static int64_t p90_risk(const int64_t *values, int count)
{
    if (count == 0) {
        return 0;
    }
    int64_t size = (int64_t)count;
    int64_t index = (size * 90 + 99) / 100 - 1;
    if (index < 0) {
        index = 0;
    }
    if (index > size - 1) {
        index = size - 1;
    }
    return values[index];
}

static const char *top_category(const Registry *reg)
{
    int64_t counts[5] = {0, 0, 0, 0, 0};
    for (int i = 0; i < reg->count; i += 1) {
        counts[reg->items[i].category] += 1;
    }
    int order[5] = {3, 0, 2, 1, 4};
    int best = 0;
    int64_t best_count = 0;
    int found = 0;
    for (int i = 0; i < 5; i += 1) {
        int category = order[i];
        if (counts[category] > best_count ||
            (found && counts[category] == best_count &&
             strcmp(dom_category_name(category),
                    dom_category_name(best)) < 0)) {
            best = category;
            best_count = counts[category];
            found = 1;
        }
    }
    return found ? dom_category_name(best) : "NONE";
}

StatusCode met_report(const Registry *reg,
                      char tokens[][LEX_TOKEN_MAX], int n, FILE *out)
{
    if (n > 2) {
        return ST_SYNTAX;
    }
    if (n == 2) {
        const char *id = tokens[1];
        if (!lex_valid_id(id)) {
            return ST_BAD_ID;
        }
        int index = reg_index(reg, id);
        if (index < 0) {
            return ST_NOT_FOUND;
        }
        const Entity *entity = reg_at(reg, index);
        int64_t fewer = 0;
        int64_t mine = dom_threat(entity->risk, entity->category);
        for (int i = 0; i < reg->count; i += 1) {
            int64_t other = dom_threat(reg->items[i].risk,
                                       reg->items[i].category);
            if (other < mine) {
                fewer += 1;
            }
        }
        int64_t pct = (1000 * fewer) / (int64_t)reg->count;
        fprintf(out, "REPORT %s target=%s risk=%" PRId64 " threat=%" PRId64
                " severity=%s status=%s size=%" PRId64 " pct=%" PRId64
                " autoq=%d\n", entity->id, entity->target, entity->risk, mine,
                dom_severity(entity->risk), dom_status_name(entity->status),
                entity->size_kb, pct, dom_auto_quarantine(entity));
        return ST_OK;
    }
    if (reg->count == 0) {
        fprintf(out, "STATS count=0 open=0 quarantined=0 critical=0 "
                "mean=0 median=0 p90=0 top=NONE\n");
        return ST_OK;
    }
    int64_t risks[REG_CAP];
    int64_t sum = 0;
    for (int i = 0; i < reg->count; i += 1) {
        risks[i] = reg->items[i].risk;
        sum += risks[i];
    }
    sort_ascending(risks, reg->count);
    fprintf(out, "STATS count=%d open=%d quarantined=%d critical=%d"
            " mean=%" PRId64 " median=%" PRId64 " p90=%" PRId64 " top=%s\n",
            reg->count, reg->open_count, reg->quarantined_count,
            reg->critical_count, sum / reg->count,
            median_risk(risks, reg->count), p90_risk(risks, reg->count),
            top_category(reg));
    return ST_OK;
}
