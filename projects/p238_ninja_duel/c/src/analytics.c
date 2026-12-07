#include "app.h"

static int int_mean(long long total, int count) {
    if (count <= 0) {
        return 0;
    }
    return (int)(total / count);
}

void analytics_stats(Store *s, History *h, char *out) {
    long long hp_sum = 0;
    long long stam_sum = 0;
    long long atk_sum = 0;
    int alive = 0;
    int count = store_count(s);
    int avg_hp = 0;
    for (int i = 0; i < s->count; i++) {
        Ninja *n = &s->items[i];
        hp_sum += n->hp;
        stam_sum += n->stamina;
        atk_sum += n->atk;
        if (n->hp > 0) {
            alive += 1;
        }
    }
    avg_hp = int_mean(hp_sum, count);
    snprintf(out, OUT_MAX,
             "STATS ninjas=%d alive=%d hp_sum=%lld stam_sum=%lld atk_sum=%lld"
             " duels=%d history=%d strikes=%d dmg_sum=%d avg_hp=%d",
             count, alive, hp_sum, stam_sum, atk_sum,
             s->duels, hist_depth(h), s->strikes, s->dmg_sum, avg_hp);
}
