#include "app.h"

void stats_line(const Roster *roster, char out[OUT_LEN]) {
    if (roster->count == 0) {
        snprintf(out, OUT_LEN,
                 "STATS count=0 total=0 avg=0 min=0 max=0 S=0 A=0 B=0 C=0 D=0");
        return;
    }
    int total = 0;
    int low = 1000000000;
    int high = -1;
    int counts[5] = {0, 0, 0, 0, 0};
    int index = 0;
    while (index < roster->count) {
        int score = quest_score(&roster->items[index]);
        total += score;
        if (score < low) {
            low = score;
        }
        if (score > high) {
            high = score;
        }
        char grade = quest_grade(score);
        if (grade == 'S') {
            counts[0] += 1;
        } else if (grade == 'A') {
            counts[1] += 1;
        } else if (grade == 'B') {
            counts[2] += 1;
        } else if (grade == 'C') {
            counts[3] += 1;
        } else {
            counts[4] += 1;
        }
        ++index;
    }
    int average = total / roster->count;
    snprintf(out, OUT_LEN,
             "STATS count=%d total=%d avg=%d min=%d max=%d "
             "S=%d A=%d B=%d C=%d D=%d",
             roster->count, total, average, low, high,
             counts[0], counts[1], counts[2], counts[3], counts[4]);
}
