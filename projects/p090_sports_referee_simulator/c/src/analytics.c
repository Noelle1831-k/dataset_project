#include "app.h"

static int median_value(const int *ordered, int count) {
    if (count == 0) {
        return 0;
    }
    int mid = count / 2;
    if (count % 2 == 1) {
        return ordered[mid];
    }
    return ordered[mid - 1];
}

void stats_lines(const Match *match, Result *result) {
    int plays = match->plays;
    int points = play_points(match);
    int fouls = match->fouls;
    int ordered[MAX_PLAYS];
    int count = plays;
    for (int i = 0; i < count; i++) {
        ordered[i] = match->play_log[i];
    }
    for (int i = 1; i < count; i++) {
        int key = ordered[i];
        int j = i - 1;
        while (j >= 0 && ordered[j] > key) {
            ordered[j + 1] = ordered[j];
            j--;
        }
        ordered[j + 1] = key;
    }
    int peak = count > 0 ? ordered[count - 1] : 0;
    int mean = plays > 0 ? points / plays : 0;
    int median = median_value(ordered, count);
    int denom = plays + fouls;
    int rate = denom > 0 ? (fouls * 10000) / denom : 0;
    char line[MAX_LINE];
    snprintf(line, MAX_LINE,
             "STATS plays=%d points=%d fouls=%d mean=%d median=%d max=%d foul_bps=%d",
             plays, points, fouls, mean, median, peak, rate);
    result_add(result, line);
}
