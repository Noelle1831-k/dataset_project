#include "common.h"

static const char *band_for_total(int64_t total)
{
    if (total < 100) return "ROOKIE";
    if (total < 300) return "STEADY";
    if (total < 600) return "STRONG";
    return "ELITE";
}

static int compare_scores(const void *left, const void *right)
{
    int64_t a = *(const int64_t *)left;
    int64_t b = *(const int64_t *)right;
    if (a < b) return -1;
    if (a > b) return 1;
    return 0;
}

void met_evaluate(const Athlete *athlete, const Plan *plans, int count,
                  Summary *summary)
{
    int64_t scores[MAX_PLANS];
    int score_count = 0;
    memset(summary, 0, sizeof(*summary));
    for (int i = 0; i < count; i++) {
        if (strcmp(plans[i].athlete_id, athlete->id) == 0
            && plans[i].status == PLAN_COMPLETED) {
            scores[score_count] = plans[i].score;
            score_count++;
        }
    }
    qsort(scores, (size_t)score_count, sizeof(int64_t), compare_scores);
    summary->sessions = score_count;
    for (int i = 0; i < score_count; i++) {
        summary->total += scores[i];
    }
    summary->average = score_count == 0 ? 0 : summary->total / score_count;
    summary->best = score_count == 0 ? 0 : scores[score_count - 1];
    if (score_count > 0) {
        int middle = score_count / 2;
        if (score_count % 2 == 1) {
            summary->median = scores[middle];
        } else {
            summary->median = (scores[middle - 1] + scores[middle]) / 2;
        }
    }
    summary->band = band_for_total(summary->total);
}

void met_report(const Athlete *athlete, const Plan *plans, int count,
                char *out, size_t cap)
{
    Summary summary;
    met_evaluate(athlete, plans, count, &summary);
    snprintf(out, cap,
             "OK REPORT athlete=%s sport=%s sessions=%lld total=%lld avg=%lld "
             "best=%lld median=%lld fatigue=%d band=%s",
             athlete->id, athlete->sport, (long long)summary.sessions,
             (long long)summary.total, (long long)summary.average,
             (long long)summary.best, (long long)summary.median,
             athlete->fatigue, summary.band);
}

void met_leaderboard_header(int count, char *out, size_t cap)
{
    snprintf(out, cap, "OK LEADERBOARD count=%d", count);
}

void met_leaderboard_line(const Athlete *athlete, int rank, char *out, size_t cap)
{
    snprintf(out, cap,
             "#%d athlete=%s sport=%s total=%lld sessions=%d",
             rank, athlete->id, athlete->sport, (long long)athlete->total,
             athlete->completed);
}
