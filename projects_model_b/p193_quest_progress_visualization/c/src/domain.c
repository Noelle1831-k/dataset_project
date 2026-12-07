#include "common.h"

int64_t dom_total_target(const Quest *quest)
{
    int64_t total = 0;
    for (int i = 0; i < quest->objective_count; i++) {
        total += quest->target[i];
    }
    return total;
}

int64_t dom_total_progress(const Quest *quest)
{
    int64_t total = 0;
    for (int i = 0; i < quest->objective_count; i++) {
        total += quest->progress[i];
    }
    return total;
}

int64_t dom_percent_bps(const Quest *quest)
{
    int64_t denominator = dom_total_target(quest);
    if (denominator <= 0) {
        return 0;
    }
    return (dom_total_progress(quest) * 10000) / denominator;
}

bool dom_all_objectives_done(const Quest *quest)
{
    for (int i = 0; i < quest->objective_count; i++) {
        if (quest->progress[i] < quest->target[i]) {
            return false;
        }
    }
    return true;
}

void dom_refresh_status(Quest *quest)
{
    if (quest->status == QS_COMPLETED) {
        return;
    }
    quest->status = dom_all_objectives_done(quest) ? QS_READY : QS_ACTIVE;
}

const char *dom_status_name(int status)
{
    if (status == QS_ACTIVE) return "ACTIVE";
    if (status == QS_READY) return "READY";
    if (status == QS_COMPLETED) return "COMPLETED";
    return "UNKNOWN";
}

int dom_status_value(const char *name)
{
    if (strcmp(name, "ACTIVE") == 0) return QS_ACTIVE;
    if (strcmp(name, "READY") == 0) return QS_READY;
    if (strcmp(name, "COMPLETED") == 0) return QS_COMPLETED;
    return -1;
}

StatusCode dom_build_quest(Quest *quest, const char *id, int64_t reward,
                           const int64_t *targets, int target_count)
{
    if (id == NULL || id[0] == '\0' || target_count < 1 || target_count > OBJ_MAX) {
        return ST_BAD_ARG;
    }
    if (reward < 0 || reward > REWARD_MAX) {
        return ST_BAD_ARG;
    }
    for (int i = 0; i < target_count; i++) {
        if (targets[i] < 1 || targets[i] > TARGET_MAX) {
            return ST_BAD_ARG;
        }
    }
    memset(quest, 0, sizeof(*quest));
    snprintf(quest->id, sizeof(quest->id), "%s", id);
    quest->reward = reward;
    quest->objective_count = target_count;
    for (int i = 0; i < target_count; i++) {
        quest->target[i] = targets[i];
        quest->progress[i] = 0;
    }
    quest->status = QS_ACTIVE;
    return ST_OK;
}

StatusCode dom_validate_progress(const Quest *quest, int objective_index,
                                 int64_t amount, int64_t *applied)
{
    if (quest->status != QS_ACTIVE) {
        return ST_STATE;
    }
    if (objective_index < 0 || objective_index >= quest->objective_count) {
        return ST_BAD_ARG;
    }
    if (amount < 1 || amount > AMOUNT_MAX) {
        return ST_BAD_ARG;
    }
    if (quest->progress[objective_index] >= quest->target[objective_index]) {
        return ST_STATE;
    }
    int64_t remaining = quest->target[objective_index] - quest->progress[objective_index];
    *applied = amount < remaining ? amount : remaining;
    return ST_OK;
}

void dom_print_row(const Quest *quest)
{
    printf("id=%s status=%s reward=%" PRId64 " progress=%" PRId64 " percent=%" PRId64,
           quest->id, dom_status_name(quest->status), quest->reward,
           dom_total_progress(quest), dom_percent_bps(quest));
}
