#include "app.h"

static int hp_total(const Player *players, int n) {
    int total = 0;
    int i = 0;
    while (i < n) {
        total += players[i].hp;
        i += 1;
    }
    return total;
}

static int kills_total(const Player *players, int n) {
    int total = 0;
    int i = 0;
    while (i < n) {
        total += players[i].kills;
        i += 1;
    }
    return total;
}

static int hp_mean(const Player *players, int n) {
    if (n == 0) {
        return 0;
    }
    return hp_total(players, n) / n;
}

void do_stats(Arena *a) {
    Player buf[MAX_PLAYERS];
    int n = 0;
    int total = 0;
    int mean = 0;
    int kills = 0;
    int squads = 0;
    int best = 0;
    int inside = 0;
    if (a == NULL) {
        printf("ERR NO_INIT\n");
        return;
    }
    n = collect_alive(a, buf, MAX_PLAYERS);
    total = hp_total(buf, n);
    mean = hp_mean(buf, n);
    kills = kills_total(buf, n);
    squads = distinct_squads(buf, n);
    best = max_weapon(buf, n);
    inside = count_in_zone(a);
    printf("STATS alive %d\n", n);
    printf("STATS hp_total %d\n", total);
    printf("STATS hp_mean %d\n", mean);
    printf("STATS kills_total %d\n", kills);
    printf("STATS squads %d\n", squads);
    printf("STATS best_weapon %d\n", best);
    printf("STATS in_zone %d\n", inside);
    printf("OK STATS %d\n", n);
}
