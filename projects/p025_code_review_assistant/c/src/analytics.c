#include "app.h"

int analytics_stats(const Engine *eng) {
    if (eng->count == 0) {
        return ERR_EMPTY;
    }
    int count = eng->count;
    int letters[5] = {0, 0, 0, 0, 0};
    double total = 0.0;
    long best_id = -1;
    double best_score = 0.0;
    long worst_id = -1;
    double worst_score = 0.0;
    for (int i = 0; i < count; i++) {
        const Entry *entry = &eng->entries[i];
        double score = entry->report.score;
        total += score;
        const char *order = "ABCDF";
        int grade = 0;
        while (grade < 5) {
            if (entry->report.grade == order[grade]) {
                break;
            }
            grade++;
        }
        if (grade < 5) {
            letters[grade] += 1;
        }
        if (best_id < 0 || score > best_score || (score == best_score && entry->id < best_id)) {
            best_id = entry->id;
            best_score = score;
        }
        if (worst_id < 0 || score < worst_score || (score == worst_score && entry->id < worst_id)) {
            worst_id = entry->id;
            worst_score = score;
        }
    }
    double average = count > 0 ? total / (double)count : 0.0;
    char buf[32];
    fmt2(average, buf);
    printf("STATS entries=%d best=%ld worst=%ld avg=%s letters=%d/%d/%d/%d/%d\n", count, best_id, worst_id, buf,
           letters[0], letters[1], letters[2], letters[3], letters[4]);
    return ERR_NONE;
}
