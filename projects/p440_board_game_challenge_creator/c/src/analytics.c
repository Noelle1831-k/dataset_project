#include "app.h"

ErrorCode stats_lines(Challenge *challenge, Output *out) {
    int total_score = 0;
    int total_spend = 0;
    int valid_count = 0;
    int best = 0;
    int worst = 0;
    for (int i = 0; i < challenge->play_count; i += 1) {
        const Play *play = &challenge->plays[i];
        total_score += play->total;
        total_spend += play->spend;
        if (play->valid == 1) {
            valid_count += 1;
        }
        if (i == 0 || play->total > best) {
            best = play->total;
        }
        if (i == 0 || play->total < worst) {
            worst = play->total;
        }
    }
    int plays = challenge->play_count;
    int avg_total = 0;
    int avg_spend = 0;
    if (plays > 0) {
        avg_total = total_score / plays;
        avg_spend = total_spend / plays;
    }
    int required_count = 0;
    for (int i = 0; i < challenge->mission_count; i += 1) {
        required_count += challenge->missions[i].required;
    }
    char line[OUT_LEN];
    snprintf(line, sizeof(line), "STATS %s %d %d %d %d %d %d %d %d",
        challenge->id, plays, valid_count, avg_total, avg_spend, best, worst,
        challenge->mission_count, required_count);
    output_add(out, line);
    return ERR_NONE;
}
