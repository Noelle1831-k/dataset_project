#include "common.h"

const char *st_name(StatusCode code)
{
    switch (code) {
        case ST_SYNTAX: return "SYNTAX";
        case ST_BAD_ARG: return "ARG";
        case ST_NOT_FOUND: return "NOT_FOUND";
        case ST_DUPLICATE: return "DUPLICATE";
        case ST_STATE: return "STATE";
        case ST_FULL: return "FULL";
        case ST_EMPTY: return "EMPTY";
        case ST_COMMAND: return "COMMAND";
        default: return "STATE";
    }
}

void met_error(StatusCode code)
{
    printf("ERR %s\n", st_name(code));
}

static int compare_rewards(const void *left_ptr, const void *right_ptr)
{
    int64_t left = *(const int64_t *)left_ptr;
    int64_t right = *(const int64_t *)right_ptr;
    if (left < right) return -1;
    if (left > right) return 1;
    return 0;
}

static int64_t median_reward(const Quest *quests, int count)
{
    int64_t values[QUEST_MAX];
    for (int i = 0; i < count; i++) {
        values[i] = quests[i].reward;
    }
    if (count == 0) {
        return 0;
    }
    qsort(values, (size_t)count, sizeof(int64_t), compare_rewards);
    if (count % 2 == 1) {
        return values[count / 2];
    }
    return (values[count / 2 - 1] + values[count / 2]) / 2;
}

static const Quest *top_quest(const Quest *quests, int count)
{
    if (count == 0) {
        return NULL;
    }
    const Quest *best = &quests[0];
    for (int i = 1; i < count; i++) {
        if (quests[i].reward > best->reward ||
            (quests[i].reward == best->reward && strcmp(quests[i].id, best->id) < 0)) {
            best = &quests[i];
        }
    }
    return best;
}

void met_report(const Quest *quests, int count, int64_t xp)
{
    int64_t active = 0;
    int64_t ready = 0;
    int64_t completed = 0;
    int64_t total_reward = 0;
    int64_t progress_total = 0;
    for (int i = 0; i < count; i++) {
        if (quests[i].status == QS_ACTIVE) active++;
        else if (quests[i].status == QS_READY) ready++;
        else if (quests[i].status == QS_COMPLETED) completed++;
        total_reward += quests[i].reward;
        progress_total += dom_percent_bps(&quests[i]);
    }
    int64_t mean = count > 0 ? total_reward / count : 0;
    int64_t median = median_reward(quests, count);
    int64_t completion_bps = count > 0 ? (completed * 10000) / count : 0;
    int64_t average_progress = count > 0 ? progress_total / count : 0;
    int64_t outliers = 0;
    for (int i = 0; i < count; i++) {
        if (quests[i].reward > mean + 1000) outliers++;
    }
    printf("REPORT quests=%d active=%" PRId64 " ready=%" PRId64
           " completed=%" PRId64 " xp=%" PRId64 "\n",
           count, active, ready, completed, xp);
    printf("METRICS mean_reward=%" PRId64 " median_reward=%" PRId64
           " completion_bps=%" PRId64 " avg_progress_bps=%" PRId64
           " outliers=%" PRId64 " total_reward=%" PRId64 "\n",
           mean, median, completion_bps, average_progress, outliers, total_reward);
    const Quest *best = top_quest(quests, count);
    if (best == NULL) {
        printf("TOP id=- reward=0 percent=0\n");
    } else {
        printf("TOP id=%s reward=%" PRId64 " percent=%" PRId64 "\n",
               best->id, best->reward, dom_percent_bps(best));
    }
}
