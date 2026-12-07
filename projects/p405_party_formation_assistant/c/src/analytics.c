#include "app.h"

ScoreParts evaluate_party(const Store *store, const int *ids, int count) {
    ScoreParts parts;
    parts.total = 0;
    parts.base = 0;
    parts.pair = 0;
    parts.bonus = 0;
    if (count <= 0) {
        return parts;
    }
    const Character *chosen[MAX_PARTY];
    int n = 0;
    int i = 0;
    while (i < count && n < MAX_PARTY) {
        int found = 0;
        int j = 0;
        while (j < store->count) {
            if (store->roster[j].id == ids[i]) {
                chosen[n] = &store->roster[j];
                n += 1;
                found = 1;
                break;
            }
            j += 1;
        }
        if (found == 0) {
            i += 1;
            continue;
        }
        i += 1;
    }
    char seen[6][CLASS_LEN];
    int distinct = 0;
    int has_tank = 0;
    int has_healer = 0;
    i = 0;
    while (i < n) {
        const Character *ch = chosen[i];
        parts.base += ch->power;
        if (strcmp(ch->cls, "tank") == 0) {
            has_tank = 1;
        }
        if (strcmp(ch->cls, "healer") == 0) {
            has_healer = 1;
        }
        int known = 0;
        int k = 0;
        while (k < distinct) {
            if (strcmp(seen[k], ch->cls) == 0) {
                known = 1;
                break;
            }
            k += 1;
        }
        if (!known && distinct < 6) {
            snprintf(seen[distinct], CLASS_LEN, "%s", ch->cls);
            distinct += 1;
        }
        i += 1;
    }
    int left = 0;
    while (left < n) {
        int right = left + 1;
        while (right < n) {
            int total = chosen[left]->synergy + chosen[right]->synergy;
            if (strcmp(chosen[left]->cls, chosen[right]->cls) == 0) {
                parts.pair += total / 4;
            } else {
                parts.pair += total / 2;
            }
            right += 1;
        }
        left += 1;
    }
    parts.bonus = distinct * 25;
    if (has_tank) {
        parts.bonus += 100;
    }
    if (has_healer) {
        parts.bonus += 100;
    }
    if (has_tank && has_healer) {
        parts.bonus += 60;
    }
    parts.total = parts.base + parts.pair + parts.bonus;
    return parts;
}

RosterStats roster_stats(const Store *store) {
    RosterStats stats;
    stats.count = store->count;
    stats.sum = 0;
    stats.mean = 0;
    stats.low = 0;
    stats.high = 0;
    stats.classes = 0;
    if (store->count == 0) {
        return stats;
    }
    stats.low = store->roster[0].power;
    stats.high = store->roster[0].power;
    char seen[6][CLASS_LEN];
    int distinct = 0;
    int i = 0;
    while (i < store->count) {
        int power = store->roster[i].power;
        stats.sum += power;
        if (power < stats.low) {
            stats.low = power;
        }
        if (power > stats.high) {
            stats.high = power;
        }
        int known = 0;
        int k = 0;
        while (k < distinct) {
            if (strcmp(seen[k], store->roster[i].cls) == 0) {
                known = 1;
                break;
            }
            k += 1;
        }
        if (!known && distinct < 6) {
            snprintf(seen[distinct], CLASS_LEN, "%s", store->roster[i].cls);
            distinct += 1;
        }
        i += 1;
    }
    stats.mean = stats.sum / stats.count;
    stats.classes = distinct;
    return stats;
}
