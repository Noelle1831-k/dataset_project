#include "app.h"

long long analytics_mean(long long total, long long count) {
    if (count <= 0) {
        return 0;
    }
    return total / count;
}

static int long_long_cmp(const void *left, const void *right) {
    long long a = *(const long long *)left;
    long long b = *(const long long *)right;
    if (a < b) {
        return -1;
    }
    if (a > b) {
        return 1;
    }
    return 0;
}

long long analytics_median(const Game *rows, int count) {
    long long *values = NULL;
    long long result = 0;
    int i = 0;
    int mid = 0;
    if (count <= 0) {
        return 0;
    }
    values = (long long *)malloc(sizeof(long long) * (size_t)count);
    if (values == NULL) {
        return 0;
    }
    for (i = 0; i < count; i += 1) {
        values[i] = rows[i].goals;
    }
    qsort(values, (size_t)count, sizeof(long long), long_long_cmp);
    mid = count / 2;
    if (count % 2 == 1) {
        result = values[mid];
    } else {
        result = (values[mid - 1] + values[mid]) / 2;
    }
    free(values);
    return result;
}

char *analytics_best_team(const Game *rows, int count, char *out, int cap) {
    int i = 0;
    int j = 0;
    char chosen[TEAM_LEN];
    long long value = -1;
    snprintf(chosen, TEAM_LEN, "%s", "");
    if (count <= 0) {
        snprintf(out, (size_t)cap, "%s", "-");
        return out;
    }
    for (i = 0; i < count; i += 1) {
        const char *name = rows[i].team;
        long long total = 0;
        int seen = 0;
        for (j = 0; j < i; j += 1) {
            if (strcmp(rows[j].team, name) == 0) {
                seen = 1;
                break;
            }
        }
        if (seen) {
            continue;
        }
        for (j = 0; j < count; j += 1) {
            if (strcmp(rows[j].team, name) == 0) {
                total += game_points(&rows[j]);
            }
        }
        if (total > value) {
            value = total;
            snprintf(chosen, TEAM_LEN, "%s", name);
        } else if (total == value && chosen[0] != '\0' &&
                   strcmp(name, chosen) < 0) {
            snprintf(chosen, TEAM_LEN, "%s", name);
        }
    }
    snprintf(out, (size_t)cap, "%s", chosen[0] == '\0' ? "-" : chosen);
    return out;
}

char *analytics_format_stats(const Game *rows, int count, const char *label,
                             int scoped, char *out, int cap) {
    int i = 0;
    long long goals = 0;
    long long assists = 0;
    long long shots = 0;
    long long poss = 0;
    long long points = 0;
    char best[TEAM_LEN];
    for (i = 0; i < count; i += 1) {
        goals += rows[i].goals;
        assists += rows[i].assists;
        shots += rows[i].shots;
        poss += rows[i].possession;
        points += game_points(&rows[i]);
    }
    analytics_best_team(rows, count, best, TEAM_LEN);
    snprintf(out, (size_t)cap,
             "STATS scope=%s games=%d goals=%lld assists=%lld shots=%lld "
             "poss=%lld points=%lld median=%lld best=%s",
             scoped ? label : "*", count, goals, assists, shots,
             analytics_mean(poss, count), points,
             analytics_median(rows, count), best);
    return out;
}

char *analytics_format_rank(int pos, const Game *game, char *out, int cap) {
    snprintf(out, (size_t)cap, "RANK %d %d %s %lld %lld", pos, game->gid,
             game->team, game->goals, game_points(game));
    return out;
}

char *analytics_format_game(const Game *game, char *out, int cap) {
    snprintf(out, (size_t)cap, "GAME %d %s %lld %lld %lld %lld %lld",
             game->gid, game->team, game->goals, game->assists, game->shots,
             game->possession, game_points(game));
    return out;
}

long long analytics_improvement(const Game *rows, int count) {
    if (count < 2) {
        return 0;
    }
    return rows[count - 1].goals - rows[count - 2].goals;
}
