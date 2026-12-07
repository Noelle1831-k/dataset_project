#include "app.h"

int rule_risk(const Rule *rule) {
    return rule->sev * 10 + rule->hits * 2 + rule->en * 50;
}

int rule_weight(const Rule *rule) {
    return rule->sev * 7 + rule->hits * 3 + 20;
}

void cmd_list(Store *store, char *out, int cap) {
    int len = snprintf(out, (size_t)cap, "LIST %d", store->current.count);
    int index = 0;
    while (index < store->current.count) {
        const Rule *rule = &store->current.rules[index];
        if (len < cap) {
            len += snprintf(out + len, (size_t)(cap - len), " %d:%s:%d:%d:%d:%d",
                            rule->rid, rule->name, rule->sev, rule->cat,
                            rule->hits, rule->en);
        }
        index += 1;
    }
}

void cmd_scan(Store *store, const char *payload, char *out, int cap) {
    int cats[8];
    int thresholds[8];
    int count = 0;
    if (!parse_payload(payload, cats, thresholds, &count)) {
        snprintf(out, (size_t)cap, "ERR BAD_PAYLOAD");
        return;
    }
    unsigned char used[CAPACITY];
    memset(used, 0, sizeof(used));
    int matched = 0;
    long long score = 0;
    int seg = 0;
    while (seg < count) {
        int index = 0;
        while (index < store->current.count) {
            const Rule *rule = &store->current.rules[index];
            if (rule->en && rule->cat == cats[seg] &&
                thresholds[seg] >= rule->hits && !used[index]) {
                used[index] = 1;
                matched += 1;
                score += rule_weight(rule);
            }
            index += 1;
        }
        seg += 1;
    }
    if (score > 10000) {
        score = 10000;
    }
    snprintf(out, (size_t)cap, "SCAN %d %lld", matched, score);
}
