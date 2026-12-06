#include "app.h"

int bed_distance(int bed, int ideal) {
    int dist = abs(bed - ideal);
    if (dist > 720) {
        dist = 1440 - dist;
    }
    return dist;
}

int log_score(const User *user, const Log *log) {
    int dev = abs(norm_duration(log->bed, log->wake) - user->target);
    int dur_score = clamp_value(100 - (dev * 100) / 240, 0, 100);
    int timing = bed_distance(log->bed, chrono_ideal(user->chrono));
    int tim_score = clamp_value(100 - (timing * 100) / 180, 0, 100);
    int base = (dur_score * 4 + tim_score * 2 + log->quality * 4) / 10;
    int bonus = log->exercise / 16;
    int penalty = log->caffeine / 20;
    if (bonus > 10) {
        bonus = 10;
    }
    if (penalty > 15) {
        penalty = 15;
    }
    return clamp_value(base + bonus - penalty, 0, 100);
}

int user_average(const User *user) {
    int total = 0;
    int index = 0;
    if (user->nlogs == 0) {
        return 0;
    }
    while (index < user->nlogs) {
        total += log_score(user, &user->logs[index]);
        index += 1;
    }
    return total / user->nlogs;
}

static int compare_users(const void *left, const void *right) {
    const User *a = *(const User *const *)left;
    const User *b = *(const User *const *)right;
    int gap = user_average(b) - user_average(a);
    int streak_gap = 0;
    if (gap != 0) {
        return gap;
    }
    streak_gap = max_streak(b) - max_streak(a);
    if (streak_gap != 0) {
        return streak_gap;
    }
    return strcmp(a->uid, b->uid);
}

int ranked_users(const World *world, User **rows, int max_rows) {
    int count = 0;
    int index = 0;
    while (index < world->nusers && count < max_rows) {
        if (world->users[index].nlogs > 0) {
            rows[count] = (User *)&world->users[index];
            count += 1;
        }
        index += 1;
    }
    qsort(rows, (size_t)count, sizeof(User *), compare_users);
    return count;
}

void handle_rank(World *world, char **toks, int ntok) {
    User *rows[MAX_USERS];
    int limit = 0;
    int count = 0;
    int shown = 0;
    if (ntok != 2) {
        printf("ERR SYNTAX\n");
        return;
    }
    if (!parse_int(toks[1], &limit)) {
        printf("ERR SYNTAX\n");
        return;
    }
    if (limit < 1 || limit > 50) {
        printf("ERR DOMAIN\n");
        return;
    }
    count = ranked_users(world, rows, MAX_USERS);
    while (shown < count && shown < limit) {
        printf("RANK %d %s %d %d\n", shown + 1, rows[shown]->uid,
               user_average(rows[shown]), rows[shown]->nlogs);
        shown += 1;
    }
    printf("END %d\n", shown);
}
