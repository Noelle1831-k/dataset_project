#include "common.h"

StatusCode met_score_components(const Hero *heroes, int count,
                                ScoreParts *parts) {
    int64_t power_total = 0;
    int64_t synergy_total = 0;
    int64_t values[MAX_PARTY_MEMBERS];
    int coverage = 0;
    int index = 0;
    int other = 0;
    if (count <= 0) {
        return ST_BAD_ARG;
    }
    for (index = 0; index < count; ++index) {
        bool seen = false;
        power_total += heroes[index].power;
        synergy_total += heroes[index].synergy;
        values[index] = heroes[index].power;
        for (other = 0; other < index; ++other) {
            if (strcmp(heroes[other].role, heroes[index].role) == 0) {
                seen = true;
                break;
            }
        }
        if (!seen) {
            ++coverage;
        }
    }
    for (index = 1; index < count; ++index) {
        int64_t value = values[index];
        other = index - 1;
        while (other >= 0 && values[other] > value) {
            values[other + 1] = values[other];
            --other;
        }
        values[other + 1] = value;
    }
    parts->avg_power = power_total / count;
    parts->avg_synergy = synergy_total / count;
    parts->coverage = coverage;
    parts->median = count % 2 == 1
                        ? values[count / 2]
                        : (values[count / 2 - 1] + values[count / 2]) / 2;
    parts->score = dom_clamp_score(parts->avg_power * 6 / 10 +
                                   parts->avg_synergy * 2 / 10 +
                                   (int64_t)coverage * 300 +
                                   (int64_t)count * 100);
    return ST_OK;
}

void met_format_eval(char *buffer, size_t size, const char *party_id,
                     int count, const ScoreParts *parts) {
    snprintf(buffer, size,
             "EVAL party=%s score=%" PRId64 " size=%d roles=%" PRId64
             " power=%" PRId64 " synergy=%" PRId64 " median=%" PRId64,
             party_id, parts->score, count, parts->coverage, parts->avg_power,
             parts->avg_synergy, parts->median);
}

void met_print_rank(const RankRow *rows, int count) {
    int index = 0;
    for (index = 0; index < count; ++index) {
        printf("RANK rank=%d party=%s score=%" PRId64 "\n", rows[index].rank,
               rows[index].party_id, rows[index].score);
    }
    printf("RANK END count=%d\n", count);
}
