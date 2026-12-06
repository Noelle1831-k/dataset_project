#include "app.h"

int skill_mean(const Store *store) {
    int count = store_player_count(store);
    if (count <= 0) {
        return 0;
    }
    int total = 0;
    for (int i = 0; i < MAX_PLAYERS; i++) {
        if (store->players[i].used) {
            total += store->players[i].skill;
        }
    }
    return total / count;
}

int skill_median(const Store *store) {
    int count = 0;
    int values[MAX_PLAYERS];
    for (int i = 0; i < MAX_PLAYERS; i++) {
        if (store->players[i].used) {
            values[count] = store->players[i].skill;
            count += 1;
        }
    }
    if (count <= 0) {
        return 0;
    }
    for (int i = 1; i < count; i++) {
        int current = values[i];
        int pos = i - 1;
        while (pos >= 0 && current < values[pos]) {
            values[pos + 1] = values[pos];
            pos -= 1;
        }
        values[pos + 1] = current;
    }
    return values[(count - 1) / 2];
}

const char *top_sport(const Store *store, int *out_count) {
    const char *best = "-";
    int best_count = 0;
    for (int i = 0; i < MAX_PLAYERS; i++) {
        if (!store->players[i].used) {
            continue;
        }
        const char *sport = store->players[i].sport;
        int count = 0;
        for (int j = 0; j < MAX_PLAYERS; j++) {
            if (store->players[j].used
                && strcmp(store->players[j].sport, sport) == 0) {
                count += 1;
            }
        }
        if (count > best_count
            || (count == best_count && best_count > 0
                && strcmp(sport, best) < 0)) {
            best = sport;
            best_count = count;
        }
    }
    *out_count = best_count;
    return best;
}

void stats_lines(const Store *store, char *out) {
    int leader_count = 0;
    const char *leader = top_sport(store, &leader_count);
    snprintf(out, REPLY_MAX,
             "PLAYERS %d\nSESSIONS %d\nMINUTES %d\nAVG_SKILL %d\n"
             "MEDIAN_SKILL %d\nPAIRS %d\nTOP_SPORT %s %d\nACTIVE %d",
             store_player_count(store), store_session_count(store),
             store_session_minutes(store), skill_mean(store),
             skill_median(store), compatible_pair_count(store),
             leader, leader_count, players_with_games(store));
}

void find_lines(const Row *rows, int count, char *out) {
    int used = snprintf(out, REPLY_MAX, "FIND %d", count);
    for (int i = 0; i < count; i++) {
        if (used >= REPLY_MAX) {
            break;
        }
        used += snprintf(out + used, REPLY_MAX - used,
                         "\n%d %s %d %d %d", i + 1, rows[i].pid,
                         rows[i].score, rows[i].overlap, rows[i].gap);
    }
}
