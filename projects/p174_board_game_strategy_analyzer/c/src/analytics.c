#include "app.h"

void format_eval(const Strategy *strat, char *buf, int cap) {
    snprintf(buf, (size_t)cap, "OK EVAL %d %d %d", strat->sid, score_of(strat), winrate_bp(strat));
}

void format_state(const Strategy *strat, char *buf, int cap) {
    snprintf(buf, (size_t)cap, "STATE %d %s %d %d %d %d %d %d", strat->sid, strat->name, strat->lane,
             strat->power, strat->games, strat->wins, strat->turns, score_of(strat));
}

void format_stats(const Store *store, char *buf, int cap) {
    static Strategy items[MAX_ITEMS];
    static int powers[MAX_ITEMS];
    int total = store_ordered(store, items);
    long long games = 0;
    long long wins = 0;
    for (int i = 0; i < total; i += 1) {
        games += items[i].games;
        wins += items[i].wins;
        powers[i] = items[i].power;
    }
    int rate = 0;
    if (games > 0) {
        rate = (int)((wins * 10000) / games);
    }
    int mean = 0;
    if (total > 0) {
        mean = (int)(store_total_power(store) / total);
    }
    int median = median_power(powers, total);
    int high = 0;
    int low = 0;
    spread_values(powers, total, &high, &low);
    snprintf(buf, (size_t)cap, "STATS %d %lld %lld %d %d %d %d %d", total, games, wins, rate, mean,
             median, high, low);
}
