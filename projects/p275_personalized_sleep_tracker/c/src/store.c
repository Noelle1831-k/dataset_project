#include "app.h"

int norm_duration(int bed, int wake) {
    int span = wake - bed;
    if (span < 0) {
        span += 1440;
    }
    return span;
}

int chrono_ideal(int chrono) {
    static const int IDEAL[3] = {1290, 1350, 1410};
    if (chrono < 0 || chrono > 2) {
        return IDEAL[1];
    }
    return IDEAL[chrono];
}

void copy_log(const Log *src, Log *dst) {
    *dst = *src;
}

int read_field(const Log *log, int field) {
    if (field == FIELD_BED) {
        return log->bed;
    }
    if (field == FIELD_WAKE) {
        return log->wake;
    }
    if (field == FIELD_QUALITY) {
        return log->quality;
    }
    if (field == FIELD_CAFFEINE) {
        return log->caffeine;
    }
    if (field == FIELD_EXERCISE) {
        return log->exercise;
    }
    return -1;
}

void write_field(Log *log, int field, int value) {
    if (field == FIELD_BED) {
        log->bed = value;
    } else if (field == FIELD_WAKE) {
        log->wake = value;
    } else if (field == FIELD_QUALITY) {
        log->quality = value;
    } else if (field == FIELD_CAFFEINE) {
        log->caffeine = value;
    } else if (field == FIELD_EXERCISE) {
        log->exercise = value;
    }
}

int date_ordinal(const char *date) {
    int year = (date[0] - '0') * 1000 + (date[1] - '0') * 100
             + (date[2] - '0') * 10 + (date[3] - '0');
    int month = (date[5] - '0') * 10 + (date[6] - '0');
    int day = (date[8] - '0') * 10 + (date[9] - '0');
    int era = 0;
    int yoe = 0;
    int shifted = 0;
    int doy = 0;
    int doe = 0;
    if (month <= 2) {
        year -= 1;
    }
    era = year / 400;
    yoe = year - era * 400;
    shifted = month > 2 ? month - 3 : month + 9;
    doy = (153 * shifted + 2) / 5 + day - 1;
    doe = yoe * 365 + yoe / 4 - yoe / 100 + doy;
    return era * 146097 + doe - 719468;
}

static int compare_ints(const void *left, const void *right) {
    int a = *(const int *)left;
    int b = *(const int *)right;
    if (a < b) {
        return -1;
    }
    if (a > b) {
        return 1;
    }
    return 0;
}

int max_streak(const User *user) {
    int days[MAX_LOGS];
    int count = 0;
    int best = 0;
    int run = 0;
    int has_prev = 0;
    int prev = 0;
    int index = 0;
    while (index < user->nlogs) {
        if (user->logs[index].quality >= 60) {
            days[count] = date_ordinal(user->logs[index].date);
            count += 1;
        }
        index += 1;
    }
    qsort(days, (size_t)count, sizeof(int), compare_ints);
    index = 0;
    while (index < count) {
        int day = days[index];
        if (has_prev && day == prev) {
            index += 1;
            continue;
        }
        if (has_prev && day == prev + 1) {
            run += 1;
        } else {
            run = 1;
        }
        prev = day;
        has_prev = 1;
        if (run > best) {
            best = run;
        }
        index += 1;
    }
    return best;
}

void world_init(World *world) {
    world->nusers = 0;
}

User *find_user(World *world, const char *uid) {
    int index = 0;
    while (index < world->nusers) {
        if (strcmp(world->users[index].uid, uid) == 0) {
            return &world->users[index];
        }
        index += 1;
    }
    return NULL;
}

User *register_user(World *world, const char *uid, const char *name, int target, int chrono) {
    User *user = NULL;
    if (world->nusers >= MAX_USERS) {
        return NULL;
    }
    user = &world->users[world->nusers];
    memset(user, 0, sizeof(User));
    snprintf(user->uid, UID_LEN, "%s", uid);
    snprintf(user->name, NAME_LEN, "%s", name);
    user->target = target;
    user->chrono = chrono;
    world->nusers += 1;
    return user;
}

int index_of(const User *user, int lid) {
    int index = 0;
    while (index < user->nlogs) {
        if (user->logs[index].lid == lid) {
            return index;
        }
        index += 1;
    }
    return -1;
}

Log *find_log(User *user, int lid) {
    int index = index_of(user, lid);
    if (index < 0) {
        return NULL;
    }
    return &user->logs[index];
}
