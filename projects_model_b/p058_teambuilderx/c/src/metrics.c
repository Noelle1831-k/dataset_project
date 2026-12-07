#include "common.h"

static int compare_i64(const void *left, const void *right)
{
    int64_t a = *(const int64_t *)left;
    int64_t b = *(const int64_t *)right;
    if (a < b) return -1;
    if (a > b) return 1;
    return 0;
}

void met_summarize(const Athlete *players, int count, Summary *summary)
{
    summary->count = count;
    summary->salary = 0;
    summary->sessions = 0;
    summary->average = 0;
    summary->median = 0;
    summary->maximum = 0;
    if (count == 0) {
        return;
    }
    int64_t ratings[MAX_PLAYERS];
    int64_t total = 0;
    for (int index = 0; index < count; index++) {
        ratings[index] = players[index].rating;
        total += players[index].rating;
        summary->salary += players[index].salary;
        summary->sessions += players[index].sessions;
    }
    qsort(ratings, (size_t)count, sizeof(int64_t), compare_i64);
    summary->average = total / count;
    if (count % 2 == 1) {
        summary->median = ratings[count / 2];
    } else {
        summary->median = (ratings[count / 2 - 1] + ratings[count / 2]) / 2;
    }
    summary->maximum = ratings[count - 1];
}

void met_render(const Athlete *players, int count, const Athlete *ranked, int ranked_count,
                int64_t budget, const char *scope, char *out)
{
    Summary summary;
    met_summarize(players, count, &summary);
    char top[TOP_TEXT];
    strcpy(top, "-");
    if (ranked_count > 0) {
        top[0] = '\0';
        for (int index = 0; index < ranked_count; index++) {
            if (index > 0) {
                strncat(top, ",", TOP_TEXT - strlen(top) - 1);
            }
            strncat(top, ranked[index].ident, TOP_TEXT - strlen(top) - 1);
        }
    }
    snprintf(out, OUT_SIZE,
             "REPORT scope=%s count=%" PRId64 " salary=%" PRId64
             " sessions=%" PRId64 " avg=%" PRId64 " median=%" PRId64
             " max=%" PRId64 " budget=%" PRId64 " top=%s",
             scope, summary.count, summary.salary, summary.sessions,
             summary.average, summary.median, summary.maximum, budget, top);
}
