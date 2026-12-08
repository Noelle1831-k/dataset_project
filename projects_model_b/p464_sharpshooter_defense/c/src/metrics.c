#include "common.h"

static void sort_scores(int64_t *values, int count) {
    int index;
    for (index = 1; index < count; index++) {
        int64_t key = values[index];
        int position = index - 1;
        while (position >= 0 && values[position] > key) {
            values[position + 1] = values[position];
            position--;
        }
        values[position + 1] = key;
    }
}

static int64_t median_value(const int64_t *values, int count) {
    int middle;
    if (count == 0) {
        return 0;
    }
    middle = count / 2;
    if (count % 2 == 1) {
        return values[middle];
    }
    return (values[middle - 1] + values[middle]) / 2;
}

static int64_t percentile90(const int64_t *values, int count) {
    int rank;
    if (count == 0) {
        return 0;
    }
    rank = (int)((90 * (int64_t)count + 99) / 100);
    return values[rank - 1];
}

void met_summarize(const Registry *registry, Summary *summary) {
    int64_t scores[MAX_SNIPERS];
    int count = 0;
    int index;
    int64_t total = 0;
    int64_t shots = 0;
    int64_t kills = 0;
    for (index = 0; index < registry->sniper_count; index++) {
        const Sniper *sniper = &registry->snipers[index];
        scores[count] = sniper->score;
        count++;
        shots += sniper->shots;
        kills += sniper->kills;
    }
    sort_scores(scores, count);
    for (index = 0; index < count; index++) {
        total += scores[index];
    }
    summary->base_hp = registry->base_hp;
    summary->ticks = registry->ticks;
    summary->snipers = registry->sniper_count;
    summary->enemies_active = reg_active_count(registry);
    summary->eliminated = registry->eliminated;
    summary->breached = registry->breached;
    summary->shots = shots;
    summary->kills = kills;
    summary->mean_score = count > 0 ? total / count : 0;
    summary->median_score = median_value(scores, count);
    summary->p90_score = percentile90(scores, count);
    summary->outliers = 0;
    for (index = 0; index < count; index++) {
        if (scores[index] > 2 * summary->mean_score) {
            summary->outliers++;
        }
    }
}

void met_format_summary(const Summary *summary, char *out, size_t cap) {
    snprintf(out, cap,
             "REPORT SUMMARY base_hp=%" PRId64 " ticks=%d snipers=%d"
             " enemies_active=%d eliminated=%" PRId64 " breached=%" PRId64
             " shots=%" PRId64 " kills=%" PRId64 " mean_score=%" PRId64
             " median_score=%" PRId64 " p90_score=%" PRId64 " outliers=%d",
             summary->base_hp, summary->ticks, summary->snipers,
             summary->enemies_active, summary->eliminated, summary->breached,
             summary->shots, summary->kills, summary->mean_score,
             summary->median_score, summary->p90_score, summary->outliers);
}

void met_format_sniper_rows(const Sniper **rows, int count,
                            char *out, size_t cap) {
    int index;
    size_t used = 0;
    used += (size_t)snprintf(out + used, cap - used, "entries=[");
    for (index = 0; index < count; index++) {
        const Sniper *row = rows[index];
        used += (size_t)snprintf(out + used, cap - used,
                                 "%sS:%s:%d:%" PRId64 ":%d:%d",
                                 index == 0 ? "" : ",", row->ident,
                                 row->lane, row->score, row->kills,
                                 row->ammo);
    }
    snprintf(out + used, cap - used, "]");
}

void met_format_enemy_rows(const Enemy **rows, int count,
                           char *out, size_t cap) {
    int index;
    size_t used = 0;
    used += (size_t)snprintf(out + used, cap - used, "entries=[");
    for (index = 0; index < count; index++) {
        const Enemy *row = rows[index];
        used += (size_t)snprintf(out + used, cap - used, "%sE:%s:%d:%d:%d",
                                 index == 0 ? "" : ",", row->ident, row->lane,
                                 row->hp, row->progress);
    }
    snprintf(out + used, cap - used, "]");
}

void met_format_rank(const Sniper **rows, int count, char *out, size_t cap) {
    int index;
    size_t used = 0;
    used += (size_t)snprintf(out + used, cap - used, "entries=[");
    for (index = 0; index < count; index++) {
        const Sniper *row = rows[index];
        used += (size_t)snprintf(out + used, cap - used,
                                 "%s%s:%" PRId64 ":%d",
                                 index == 0 ? "" : ",", row->ident,
                                 row->score, row->kills);
    }
    snprintf(out + used, cap - used, "]");
}
