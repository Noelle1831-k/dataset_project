#include "app.h"

#define RATING_GOAL 300
#define RATING_ASSIST 200
#define RATING_SHOT 50

Stats aggregate(Store *st, const char *tid) {
    Stats stats;
    memset(&stats, 0, sizeof(stats));
    Game *games[MAX_GAMES];
    int count = store_games_of(st, tid, games, MAX_GAMES);
    stats.games = count;
    if (count == 0) {
        snprintf(stats.best, sizeof(stats.best), "-");
        return stats;
    }
    int total_goals = 0;
    int total_assists = 0;
    int total_shots = 0;
    int total_poss = 0;
    for (int i = 0; i < count; i += 1) {
        total_goals += games[i]->goals;
        total_assists += games[i]->assists;
        total_shots += games[i]->shots;
        total_poss += games[i]->poss;
    }
    int mean_goals = total_goals / count;
    int mean_assists = total_assists / count;
    int mean_shots = total_shots / count;
    stats.mean_poss = total_poss / count;
    stats.rating = mean_goals * RATING_GOAL + mean_assists * RATING_ASSIST;
    stats.rating += mean_shots * RATING_SHOT + stats.mean_poss / 100;
    stats.goals = total_goals;
    stats.assists = total_assists;
    stats.shots = total_shots;
    sort_by_gid(games, count);
    Game *best = games[0];
    for (int i = 1; i < count; i += 1) {
        Game *game = games[i];
        int left[4] = {game->goals, game->assists, game->shots, game->poss};
        int right[4] = {best->goals, best->assists, best->shots, best->poss};
        bool greater = false;
        for (int key = 0; key < 4; key += 1) {
            if (left[key] > right[key]) {
                greater = true;
                break;
            }
            if (left[key] < right[key]) {
                break;
            }
        }
        if (greater) {
            best = game;
        }
    }
    snprintf(stats.best, sizeof(stats.best), "%s", best->gid);
    return stats;
}

void format_stats(char *buf, size_t cap, const char *tid, const Stats *stats) {
    snprintf(buf, cap, "STATS %s games=%d goals=%d assists=%d shots=%d poss=%d rating=%d best=%s",
             tid, stats->games, stats->goals, stats->assists, stats->shots,
             stats->mean_poss, stats->rating, stats->best);
}

const char *compare_verdict(const Stats *left, const Stats *right) {
    if (left->rating > right->rating) {
        return "A";
    }
    if (left->rating < right->rating) {
        return "B";
    }
    if (left->goals > right->goals) {
        return "A";
    }
    if (left->goals < right->goals) {
        return "B";
    }
    if (left->mean_poss > right->mean_poss) {
        return "A";
    }
    if (left->mean_poss < right->mean_poss) {
        return "B";
    }
    return "TIE";
}

void cmd_stats(Store *st, const Tokens *tokens) {
    if (tokens->count != 2 && tokens->count != 3) {
        printf("ERR USAGE\n");
        return;
    }
    for (int i = 1; i < tokens->count; i += 1) {
        if (!valid_id(tokens->tokens[i])) {
            printf("ERR BAD_ID\n");
            return;
        }
    }
    for (int i = 1; i < tokens->count; i += 1) {
        if (store_find_team(st, tokens->tokens[i]) == NULL) {
            printf("ERR NO_TEAM\n");
            return;
        }
    }
    char line[256];
    Stats left = aggregate(st, tokens->tokens[1]);
    format_stats(line, sizeof(line), tokens->tokens[1], &left);
    printf("%s\n", line);
    if (tokens->count == 2) {
        return;
    }
    Stats right = aggregate(st, tokens->tokens[2]);
    format_stats(line, sizeof(line), tokens->tokens[2], &right);
    printf("%s\n", line);
    printf("CMP %s %s rating_diff=%d goals_diff=%d poss_diff=%d verdict=%s\n",
           tokens->tokens[1], tokens->tokens[2],
           left.rating - right.rating, left.goals - right.goals,
           left.mean_poss - right.mean_poss, compare_verdict(&left, &right));
}
