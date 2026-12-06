#include "app.h"

long long avg_of(long long total, long long count) {
    if (count <= 0) {
        return 0;
    }
    return total / count;
}

int met_flag(const User *user) {
    if (user->goal > 0 && user->points >= user->goal) {
        return 1;
    }
    return 0;
}

void print_user_line(const User *user) {
    printf("USER %s level=%d attempts=%d points=%lld avg=%lld best=%d goal=%d met=%d\n",
           user->uid, user->level, user->attempts, user->points,
           avg_of(user->score_sum, user->attempts), user->best, user->goal,
           met_flag(user));
}

void print_skill_line(const char *name, long long attempts, long long points,
                      long long score_sum) {
    printf("SKILL %s attempts=%lld points=%lld avg=%lld\n",
           name, attempts, points, avg_of(score_sum, attempts));
}

void print_global_stats(const State *st) {
    long long points = total_points(st);
    printf("STATS users=%d exercises=%d logs=%d points=%lld avg=%lld\n",
           st->user_count, st->exercise_count, st->log_count, points,
           avg_of(points, st->log_count));
}
