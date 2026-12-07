#include "common.h"

StatusCode dom_hhmm(const char *text, int *value) {
    int64_t raw = 0;
    if (lex_int(text, &raw) != ST_OK) return ST_RANGE;
    if (raw > 2359 || raw % 100 > 59) return ST_RANGE;
    *value = (int)(raw / 100) * 60 + (int)(raw % 100);
    return ST_OK;
}

void dom_hhmm_text(int value, char out[5]) {
    snprintf(out, 5, "%02d%02d", value / 60, value % 60);
}

StatusCode dom_date(const char *text, int *value) {
    int64_t raw = 0;
    if (lex_int(text, &raw) != ST_OK) return ST_RANGE;
    if (raw < 20000101 || raw > 21001231 || raw / 100 % 100 < 1 ||
        raw / 100 % 100 > 12 || raw % 100 < 1 || raw % 100 > 31) return ST_RANGE;
    *value = (int)raw;
    return ST_OK;
}

int dom_duration(int bed, int wake) {
    return (wake - bed + 1440) % 1440;
}

int dom_habit(int caffeine, int exercise) {
    int value = 100 - 6 * caffeine + 4 * exercise;
    if (value < 0) value = 0;
    if (value > 100) value = 100;
    return value;
}

int dom_score(const User *user) {
    int duration = dom_duration(user->bed, user->wake);
    int difference = abs(duration - user->goal);
    int duration_score = 100 - (difference > 200 ? 100 : difference / 2);
    int habit = dom_habit(user->caffeine, user->exercise);
    return (40 * duration_score + 30 * user->quality + 30 * habit) / 100;
}

const char *dom_advice(const User *user) {
    int duration = dom_duration(user->bed, user->wake);
    if (abs(duration - user->goal) > 45) return "ADJUST_DURATION";
    if (user->caffeine >= 6) return "REDUCE_CAFFEINE";
    if (user->exercise < 3) return "MORE_EXERCISE";
    return "MAINTAIN";
}

User dom_user(const char *uid, int bed, int wake, int goal) {
    User user;
    memset(&user, 0, sizeof(user));
    strcpy(user.uid, uid);
    user.bed = bed;
    user.wake = wake;
    user.goal = goal;
    user.quality = 50;
    return user;
}

Log dom_log(const char *uid, int date, int quality, int caffeine, int exercise) {
    Log entry;
    memset(&entry, 0, sizeof(entry));
    strcpy(entry.uid, uid);
    entry.date = date;
    entry.quality = quality;
    entry.caffeine = caffeine;
    entry.exercise = exercise;
    return entry;
}
