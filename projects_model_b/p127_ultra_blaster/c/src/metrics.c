#include "common.h"

static void sort_values(int64_t *values, int count) {
    int index;
    for (index = 1; index < count; index += 1) {
        int64_t held = values[index];
        int cursor = index;
        while (cursor > 0 && values[cursor - 1] > held) {
            values[cursor] = values[cursor - 1];
            cursor -= 1;
        }
        values[cursor] = held;
    }
}

void met_summarize(const DomEnemy *enemies, int count, Metrics *metrics) {
    int64_t hulls[REG_MAX];
    int64_t threats[REG_MAX];
    int hull_count = 0;
    int threat_count = 0;
    int64_t bounty_total = 0;
    int64_t hull_total = 0;
    int index;
    memset(metrics, 0, sizeof(*metrics));
    for (index = 0; index < count; index += 1) {
        threats[threat_count++] = enemies[index].threat;
        bounty_total += enemies[index].bounty;
        if (enemies[index].hull > 0) {
            hulls[hull_count++] = enemies[index].hull;
            hull_total += enemies[index].hull;
        }
    }
    sort_values(hulls, hull_count);
    sort_values(threats, threat_count);
    metrics->total = (int64_t)count;
    metrics->alive = (int64_t)hull_count;
    metrics->destroyed = metrics->total - metrics->alive;
    if (hull_count > 0) {
        metrics->mean_hull = hull_total / (int64_t)hull_count;
        if (hull_count % 2 == 1) {
            metrics->median_hull = hulls[hull_count / 2];
        } else {
            metrics->median_hull = (hulls[hull_count / 2 - 1]
                                    + hulls[hull_count / 2]) / 2;
        }
    }
    if (threat_count > 0) {
        int64_t rank = (9 * (int64_t)threat_count + 9) / 10;
        int position = (int)(rank - 1);
        if (position < 0) {
            position = 0;
        }
        metrics->p90_threat = threats[position];
        metrics->max_threat = threats[threat_count - 1];
    }
    if (count > 0) {
        metrics->mean_bounty = bounty_total / (int64_t)count;
    }
    if (metrics->mean_hull > 0) {
        for (index = 0; index < hull_count; index += 1) {
            if (hulls[index] > metrics->mean_hull * 2) {
                metrics->outliers += 1;
            }
        }
    }
}

void met_header(char *out, size_t cap, const World *world, const Metrics *metrics,
                int64_t matched, int64_t shown) {
    snprintf(out, cap,
             "OK REPORT callsign=%s tick=%" PRId64 " score=%" PRId64
             " hull=%" PRId64 " shield=%" PRId64 " energy=%" PRId64
             " credits=%" PRId64 " total=%" PRId64 " alive=%" PRId64
             " destroyed=%" PRId64 " match=%" PRId64 " shown=%" PRId64
             " mean_hull=%" PRId64 " median_hull=%" PRId64
             " p90_threat=%" PRId64 " max_threat=%" PRId64
             " mean_bounty=%" PRId64 " outliers=%" PRId64,
             world->callsign, world->tick, world->score, world->hull,
             world->shield, world->energy, world->credits, metrics->total,
             metrics->alive, metrics->destroyed, matched, shown,
             metrics->mean_hull, metrics->median_hull, metrics->p90_threat,
             metrics->max_threat, metrics->mean_bounty, metrics->outliers);
}

void met_row(char *out, size_t cap, const DomEnemy *enemy) {
    snprintf(out, cap,
             "ROW id=%s hull=%" PRId64 " threat=%" PRId64 " bounty=%" PRId64
             " state=%s",
             enemy->id, enemy->hull, enemy->threat, enemy->bounty,
             dom_state(enemy));
}
