#include "app.h"

static const char *ISSUE_NAMES[7] = {
    "NODATA", "DURATION", "BEDTIME", "CAFFEINE", "EXERCISE", "QUALITY", "OPTIMAL"
};

int isqrt_int(int value) {
    int low = 0;
    int high = value;
    int mid = 0;
    if (value <= 0) {
        return 0;
    }
    while (low < high) {
        mid = (low + high + 1) / 2;
        if (mid * mid <= value) {
            low = mid;
        } else {
            high = mid - 1;
        }
    }
    return low;
}

void compute_averages(const User *user, AverageSet *out) {
    int total_dur = 0;
    int total_q = 0;
    int total_score = 0;
    int total_bed = 0;
    int index = 0;
    out->count = user->nlogs;
    out->avg_dur = 0;
    out->avg_q = 0;
    out->avg_score = 0;
    out->avg_bed = 0;
    if (out->count == 0) {
        return;
    }
    while (index < user->nlogs) {
        total_dur += norm_duration(user->logs[index].bed, user->logs[index].wake);
        total_q += user->logs[index].quality;
        total_score += log_score(user, &user->logs[index]);
        total_bed += user->logs[index].bed;
        index += 1;
    }
    out->avg_dur = total_dur / out->count;
    out->avg_q = total_q / out->count;
    out->avg_score = total_score / out->count;
    out->avg_bed = total_bed / out->count;
}

int bed_spread(const User *user, int mean_bed) {
    int count = user->nlogs;
    int squares = 0;
    int index = 0;
    if (count == 0) {
        return 0;
    }
    while (index < count) {
        int delta = user->logs[index].bed - mean_bed;
        squares += delta * delta;
        index += 1;
    }
    return isqrt_int(squares / count);
}

const Log *best_log(const User *user, int *best_score) {
    const Log *best = NULL;
    int index = 0;
    *best_score = -1;
    while (index < user->nlogs) {
        const Log *log = &user->logs[index];
        int score = log_score(user, log);
        if (score > *best_score ||
            (score == *best_score && best != NULL && log->lid < best->lid)) {
            best = log;
            *best_score = score;
        }
        index += 1;
    }
    return best;
}

void handle_stats(World *world, char **toks, int ntok) {
    User *user = NULL;
    AverageSet stats;
    int spread = 0;
    int streak = 0;
    int best_score = 0;
    const Log *best = NULL;
    if (ntok != 2) {
        printf("ERR SYNTAX\n");
        return;
    }
    user = find_user(world, toks[1]);
    if (user == NULL) {
        printf("ERR NOENT\n");
        return;
    }
    compute_averages(user, &stats);
    if (stats.count == 0) {
        printf("STAT %s 0 0 0 0 0 0 -1 0\n", user->uid);
        return;
    }
    spread = bed_spread(user, stats.avg_bed);
    streak = max_streak(user);
    best = best_log(user, &best_score);
    printf("STAT %s %d %d %d %d %d %d %d %d\n", user->uid, stats.count,
           stats.avg_dur, stats.avg_q, stats.avg_score, spread, streak,
           best->lid, best_score);
}

void handle_rec(World *world, char **toks, int ntok) {
    User *user = NULL;
    AverageSet stats;
    int issues[6];
    int values[6];
    int count = 0;
    int total_caf = 0;
    int total_ex = 0;
    int delta = 0;
    int timing = 0;
    int index = 0;
    if (ntok != 2) {
        printf("ERR SYNTAX\n");
        return;
    }
    user = find_user(world, toks[1]);
    if (user == NULL) {
        printf("ERR NOENT\n");
        return;
    }
    compute_averages(user, &stats);
    if (stats.count == 0) {
        issues[0] = 0;
        values[0] = 0;
        count = 1;
    } else {
        delta = stats.avg_dur - user->target;
        if (abs(delta) > 60) {
            issues[count] = 1;
            values[count] = delta;
            count += 1;
        }
        timing = bed_distance(stats.avg_bed, chrono_ideal(user->chrono));
        if (timing > 60) {
            issues[count] = 2;
            values[count] = stats.avg_bed;
            count += 1;
        }
        while (index < user->nlogs) {
            total_caf += user->logs[index].caffeine;
            total_ex += user->logs[index].exercise;
            index += 1;
        }
        if (total_caf / stats.count > 150) {
            issues[count] = 3;
            values[count] = total_caf / stats.count;
            count += 1;
        }
        if (total_ex / stats.count < 30) {
            issues[count] = 4;
            values[count] = total_ex / stats.count;
            count += 1;
        }
        if (stats.avg_q < 65) {
            issues[count] = 5;
            values[count] = stats.avg_q;
            count += 1;
        }
        if (count == 0) {
            issues[count] = 6;
            values[count] = stats.avg_score;
            count += 1;
        }
    }
    index = 0;
    while (index < count) {
        printf("REC %s %s %d\n", user->uid, ISSUE_NAMES[issues[index]], values[index]);
        index += 1;
    }
    printf("END %d\n", count);
}
