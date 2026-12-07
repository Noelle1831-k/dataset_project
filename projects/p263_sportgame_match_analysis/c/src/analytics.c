#include "app.h"

void summarize(const MatchList *matches, StatsSummary *summary) {
    memset(summary, 0, sizeof(*summary));
    summary->count = (int)matches->count;
    int rating_sum = 0;
    for (size_t index = 0; index < matches->count; ++index) {
        summary->goals += matches->items[index].goals;
        summary->assists += matches->items[index].assists;
        summary->minutes += matches->items[index].minutes;
        rating_sum += matches->items[index].rating;
    }
    if (summary->count > 0) {
        summary->average = rating_sum / summary->count;
    } else {
        summary->average = 0;
    }
    BestMatch best;
    best_match(matches, &best);
    if (best.found) {
        strcpy(summary->best_id, best.record.id);
        summary->best_score = best.score;
    } else {
        strcpy(summary->best_id, "-");
        summary->best_score = 0;
    }
}

void print_stats(const StatsSummary *summary) {
    printf("STATS %d %d %d %d %d %s %d\n", summary->count, summary->goals,
           summary->assists, summary->minutes, summary->average,
           summary->best_id, summary->best_score);
}
