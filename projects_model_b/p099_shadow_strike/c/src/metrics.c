#include "common.h"

static int compare_ints(const void *left, const void *right)
{
    int64_t a = *(const int64_t *)left;
    int64_t b = *(const int64_t *)right;
    if (a < b) {
        return -1;
    }
    if (a > b) {
        return 1;
    }
    return 0;
}

int64_t met_median(const int64_t values[], int count)
{
    int64_t ordered[MAX_AGENTS];
    int index;
    if (count == 0) {
        return 0;
    }
    for (index = 0; index < count; ++index) {
        ordered[index] = values[index];
    }
    qsort(ordered, (size_t)count, sizeof(int64_t), compare_ints);
    if (count % 2 == 1) {
        return ordered[count / 2];
    }
    return (ordered[count / 2 - 1] + ordered[count / 2]) / 2;
}

Metrics met_evaluate(const Registry *registry, const Mission *mission)
{
    Metrics values;
    int64_t scores[MAX_AGENTS];
    int index;
    memset(&values, 0, sizeof(values));
    for (index = 0; index < registry->agent_count; ++index) {
        scores[index] = registry->agents[index].score;
    }
    values.agents = reg_agent_count(registry);
    values.targets = reg_target_count(registry);
    values.active_targets = reg_active_targets(registry);
    values.eliminated = reg_eliminated_targets(registry);
    values.silent_hits = mission->silent_hits;
    values.completion_bp =
        values.eliminated * 10000 / (values.targets > 0 ? values.targets : 1);
    values.average_score =
        reg_total_score(registry) / (values.agents > 0 ? values.agents : 1);
    values.median_score = met_median(scores, registry->agent_count);
    values.max_score = 0;
    for (index = 0; index < registry->agent_count; ++index) {
        if (scores[index] > values.max_score) {
            values.max_score = scores[index];
        }
    }
    values.efficiency_bp =
        mission->silent_hits * 10000 / (mission->turn > 0 ? mission->turn : 1);
    return values;
}

void met_format_state(const Registry *registry, const Mission *mission,
                      char out[], size_t size)
{
    snprintf(out, size,
             "STATE mission=%s status=%s security=%" PRId64
             " alert=%" PRId64 " alert_limit=%" PRId64
             " turn=%" PRId64 " turn_limit=%" PRId64
             " agents=%" PRId64 " targets=%" PRId64 "/%" PRId64
             " score=%" PRId64,
             mission->mission_id, dom_status_name(mission->status),
             mission->security, mission->alert, mission->alert_limit,
             mission->turn, mission->turn_limit, reg_agent_count(registry),
             reg_active_targets(registry), reg_target_count(registry),
             reg_total_score(registry));
}

void met_format_metrics(const Registry *registry, const Mission *mission,
                        char out[], size_t size)
{
    Metrics values = met_evaluate(registry, mission);
    snprintf(out, size,
             "METRICS agents=%" PRId64 " targets=%" PRId64
             " active_targets=%" PRId64 " eliminated=%" PRId64
             " silent_hits=%" PRId64 " completion_bp=%" PRId64
             " average_score=%" PRId64 " median_score=%" PRId64
             " max_score=%" PRId64 " efficiency_bp=%" PRId64,
             values.agents, values.targets, values.active_targets,
             values.eliminated, values.silent_hits, values.completion_bp,
             values.average_score, values.median_score, values.max_score,
             values.efficiency_bp);
}

int met_format_leaderboard(const Agent rows[], int count, char out[][256],
                           size_t size)
{
    int rank;
    (void)size;
    snprintf(out[0], 256, "LEADERBOARD count=%d", count);
    for (rank = 0; rank < count; ++rank) {
        snprintf(out[rank + 1], 256,
                 "RANK %d id=%s score=%" PRId64 " strikes=%" PRId64
                 " detections=%" PRId64,
                 rank + 1, rows[rank].agent_id, rows[rank].score,
                 rows[rank].strikes, rows[rank].detections);
    }
    return count + 1;
}
