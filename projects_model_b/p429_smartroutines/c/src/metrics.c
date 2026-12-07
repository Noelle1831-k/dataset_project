#include "common.h"

static int i64_cmp(const void *left, const void *right) {
    int64_t a = *(const int64_t *)left;
    int64_t b = *(const int64_t *)right;
    if (a != b) {
        return a < b ? -1 : 1;
    }
    return 0;
}

int64_t met_average(const int64_t *values, int count) {
    if (count <= 0) {
        return 0;
    }
    int64_t total = 0;
    for (int i = 0; i < count; i++) {
        total += values[i];
    }
    return total / count;
}

int64_t met_median(const int64_t *values, int count) {
    if (count <= 0) {
        return 0;
    }
    int64_t ordered[MAX_LOGS];
    for (int i = 0; i < count; i++) {
        ordered[i] = values[i];
    }
    qsort(ordered, (size_t)count, sizeof(int64_t), i64_cmp);
    int mid = count / 2;
    if (count % 2 == 1) {
        return ordered[mid];
    }
    return (ordered[mid - 1] + ordered[mid]) / 2;
}

int64_t met_score(int minutes, int effort, int planned) {
    if (planned <= 0) {
        return 0;
    }
    int64_t raw = (int64_t)minutes * effort * 100 / planned;
    return raw < 1000 ? raw : 1000;
}

ErrCode met_report(const Registry *registry, const char *uid, char *out, size_t cap) {
    Profile *profile = reg_find_profile((Registry *)registry, uid);
    if (profile == NULL) {
        return ERR_NOPROFILE;
    }
    int64_t scores[MAX_LOGS];
    int count = 0;
    int64_t minutes = 0;
    for (int i = 0; i < registry->log_count; i++) {
        const LogEntry *entry = &registry->logs[i];
        if (strcmp(entry->uid, uid) == 0) {
            scores[count] = entry->score;
            count++;
            minutes += entry->minutes;
        }
    }
    int64_t denom = (int64_t)profile->minutes * (count > 0 ? count : 1);
    int64_t adherence = minutes * 100 / denom;
    if (adherence > 100) {
        adherence = 100;
    }
    int64_t best = 0;
    for (int i = 0; i < count; i++) {
        if (scores[i] > best) {
            best = scores[i];
        }
    }
    char focus[ENUM_BUF];
    srch_focus(registry, uid, focus, sizeof(focus));
    snprintf(out, cap,
             "OK REPORT uid=%s logs=%d minutes=%" PRId64 " avg=%" PRId64
             " median=%" PRId64 " best=%" PRId64 " adherence=%" PRId64
             " focus=%s",
             uid, count, minutes, met_average(scores, count),
             met_median(scores, count), best, adherence, focus);
    return ERR_NONE;
}

void met_render_filter(const Exercise *rows, int count) {
    printf("OK FILTER count=%d\n", count);
    for (int i = 0; i < count; i++) {
        printf("EX %s %s %s %d %d %s\n", rows[i].id, rows[i].name, rows[i].muscle,
               rows[i].minutes, rows[i].intensity, rows[i].equip);
    }
}

void met_render_leaderboard(const LeaderRow *rows, int count) {
    printf("OK LEADERBOARD count=%d\n", count);
    for (int i = 0; i < count; i++) {
        printf("LB %d %s score=%" PRId64 " minutes=%" PRId64 " logs=%d\n",
               i + 1, rows[i].uid, rows[i].score, rows[i].minutes, rows[i].logs);
    }
}

const char *err_name(ErrCode code) {
    switch (code) {
        case ERR_SYNTAX: return "SYNTAX";
        case ERR_TYPE: return "TYPE";
        case ERR_RANGE: return "RANGE";
        case ERR_DUP: return "DUP";
        case ERR_NOTFOUND: return "NOTFOUND";
        case ERR_NOEXERCISE: return "NOEXERCISE";
        case ERR_NOPROFILE: return "NOPROFILE";
        case ERR_MISMATCH: return "MISMATCH";
        case ERR_UNKNOWN: return "UNKNOWN";
        default: return "NONE";
    }
}
