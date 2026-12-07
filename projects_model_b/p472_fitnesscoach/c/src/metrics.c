#include "common.h"

static int met_cmp_i64(const void *left, const void *right) {
    int64_t a = *(const int64_t *)left;
    int64_t b = *(const int64_t *)right;
    if (a < b) return -1;
    if (a > b) return 1;
    return 0;
}

static int64_t met_mean(int64_t total, int count) {
    return count > 0 ? total / count : 0;
}

static int64_t met_median(const Client *client) {
    if (client->nsessions <= 0) return 0;
    int64_t values[MAX_SESSIONS];
    memcpy(values, client->sessions, sizeof(int64_t) * (size_t)client->nsessions);
    qsort(values, (size_t)client->nsessions, sizeof(int64_t), met_cmp_i64);
    int mid = client->nsessions / 2;
    if (client->nsessions % 2 == 1) return values[mid];
    return (values[mid - 1] + values[mid]) / 2;
}

static int64_t met_percentile90(const Client *client) {
    if (client->nsessions <= 0) return 0;
    int64_t values[MAX_SESSIONS];
    memcpy(values, client->sessions, sizeof(int64_t) * (size_t)client->nsessions);
    qsort(values, (size_t)client->nsessions, sizeof(int64_t), met_cmp_i64);
    int index = (int)((9 * (int64_t)client->nsessions + 9) / 10 - 1);
    return values[index < 0 ? 0 : index];
}

void out_reset(Lines *out) {
    out->count = 0;
}

void out_add(Lines *out, const char *fmt, ...) {
    if (out->count >= MAX_OUT_LINES) return;
    va_list args;
    va_start(args, fmt);
    vsnprintf(out->items[out->count], MAX_OUT_LEN, fmt, args);
    va_end(args);
    out->count += 1;
}

StatusCode met_render(const Client *client, Lines *out) {
    char plan[24] = "-";
    if (client->has_plan) snprintf(plan, sizeof(plan), "%dx%d", client->plan_weeks, client->plan_days);
    char muscles[128] = "";
    for (int i = 0; i < MUS_COUNT; ++i) {
        if (client->muscles[i] <= 0) continue;
        char part[48];
        snprintf(part, sizeof(part), "%s:%" PRId64, MUSCLE_NAMES[i], client->muscles[i]);
        if (muscles[0] != '\0') strcat(muscles, ",");
        strcat(muscles, part);
    }
    if (muscles[0] == '\0') strcpy(muscles, "-");
    out_add(out, "REPORT user=%s goal=%s level=%d equip=%s sessions=%d volume=%" PRId64
            " mean=%" PRId64 " median=%" PRId64 " p90=%" PRId64 " best=%" PRId64
            " muscles=%s plan=%s",
            client->id, dom_goal_name(client->goal), client->level, dom_equip_name(client->equip),
            client->count, client->total, met_mean(client->total, client->count),
            met_median(client), met_percentile90(client), client->best, muscles, plan);
    return ST_OK;
}
