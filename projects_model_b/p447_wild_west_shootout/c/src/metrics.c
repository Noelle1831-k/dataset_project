#include "common.h"

int64_t met_mean(const int64_t *values, int count) {
    int64_t total = 0;
    for (int index = 0; index < count; ++index) total += values[index];
    return count == 0 ? 0 : total / count;
}

static void met_sort(int64_t *values, int count) {
    for (int index = 1; index < count; ++index) {
        int64_t moving = values[index];
        int scan = index - 1;
        while (scan >= 0 && values[scan] > moving) {
            values[scan + 1] = values[scan];
            --scan;
        }
        values[scan + 1] = moving;
    }
}

int64_t met_median(const int64_t *values, int count) {
    if (count == 0) return 0;
    int64_t copied[REG_MAX];
    for (int index = 0; index < count; ++index) copied[index] = values[index];
    met_sort(copied, count);
    int middle = count / 2;
    if (count % 2 == 1) return copied[middle];
    return (copied[middle - 1] + copied[middle]) / 2;
}

int64_t met_percentile(const int64_t *values, int count, int64_t percent) {
    if (count == 0) return 0;
    int64_t copied[REG_MAX];
    for (int index = 0; index < count; ++index) copied[index] = values[index];
    met_sort(copied, count);
    int64_t rank = (percent * count + 99) / 100;
    int64_t index = rank - 1;
    if (index < 0) index = 0;
    if (index > count - 1) index = count - 1;
    return copied[index];
}

Summary met_summarize(const Combatant *entities, int count) {
    Summary summary = {0, 0, 0, 0, 0};
    int64_t scores[REG_MAX];
    int64_t hit_points[REG_MAX];
    summary.count = count;
    for (int index = 0; index < count; ++index) {
        scores[index] = dom_score(&entities[index]);
        hit_points[index] = entities[index].hp;
        if (strcmp(entities[index].status, "up") == 0) ++summary.up;
    }
    summary.mean_hp = met_mean(hit_points, count);
    summary.median_score = met_median(scores, count);
    summary.p90_score = met_percentile(scores, count, 90);
    return summary;
}

void met_combatant(const Combatant *entity, char *out, size_t cap) {
    snprintf(out, cap, "C %s name=%s role=%s hp=%" PRId64
             " ammo=%" PRId64 " acc=%" PRId64 " bounty=%" PRId64
             " kills=%" PRId64 " status=%s score=%" PRId64,
             entity->ident, entity->name, entity->role, entity->hp,
             entity->ammo, entity->acc, entity->bounty, entity->kills,
             entity->status, dom_score(entity));
}

static int met_append(char *out, size_t cap, int used, const char *text) {
    size_t remaining = cap > (size_t)used ? cap - (size_t)used : 0;
    if (remaining == 0) return used;
    int added = snprintf(out + used, remaining, "%s", text);
    if (added <= 0) return used;
    if ((size_t)added >= remaining) return (int)(cap - 1);
    return used + added;
}

int met_format_filter(const Combatant *entities, int count, char *out, size_t cap) {
    Summary summary = met_summarize(entities, count);
    char line[160];
    snprintf(line, sizeof(line), "FILTER count=%" PRId64 " up=%" PRId64
             " mean_hp=%" PRId64 " median_score=%" PRId64 "\n",
             summary.count, summary.up, summary.mean_hp, summary.median_score);
    int used = met_append(out, cap, 0, line);
    for (int index = 0; index < count; ++index) {
        met_combatant(&entities[index], line, sizeof(line));
        size_t length = strlen(line);
        line[length] = '\n';
        line[length + 1] = '\0';
        used = met_append(out, cap, used, line);
    }
    return used;
}

int met_format_leaderboard(const char *metric, const Combatant *entities,
                           int count, char *out, size_t cap) {
    char line[160];
    snprintf(line, sizeof(line), "LEADERBOARD metric=%s count=%d\n", metric, count);
    int used = met_append(out, cap, 0, line);
    for (int index = 0; index < count; ++index) {
        snprintf(line, sizeof(line), "RANK %d id=%s value=%" PRId64
                 " score=%" PRId64 "\n", index + 1, entities[index].ident,
                 srch_metric(&entities[index], metric), dom_score(&entities[index]));
        used = met_append(out, cap, used, line);
    }
    return used;
}
