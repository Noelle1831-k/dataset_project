#include "common.h"

static bool status_valid(const char *status)
{
    return strcmp(status, "all") == 0 || strcmp(status, "active") == 0 ||
           strcmp(status, "eliminated") == 0;
}

static bool agent_before(const Agent *left, const Agent *right, const char *key)
{
    if (strcmp(key, "score") == 0 && left->score != right->score) {
        return left->score > right->score;
    }
    if (strcmp(key, "skill") == 0 && left->skill != right->skill) {
        return left->skill > right->skill;
    }
    if (strcmp(key, "stealth") == 0 && left->stealth != right->stealth) {
        return left->stealth > right->stealth;
    }
    if (strcmp(key, "strikes") == 0 && left->strikes != right->strikes) {
        return left->strikes > right->strikes;
    }
    return strcmp(left->agent_id, right->agent_id) < 0;
}

static bool target_before(const Target *left, const Target *right, const char *key)
{
    if (strcmp(key, "guard") == 0 && left->guard != right->guard) {
        return left->guard > right->guard;
    }
    if (strcmp(key, "value") == 0 && left->value != right->value) {
        return left->value > right->value;
    }
    if (strcmp(key, "status") == 0 && left->active != right->active) {
        return left->active;
    }
    return strcmp(left->target_id, right->target_id) < 0;
}

static void sort_agents(Agent rows[], int count, const char *key)
{
    int index;
    for (index = 1; index < count; ++index) {
        Agent value = rows[index];
        int slot = index - 1;
        while (slot >= 0 && !agent_before(&rows[slot], &value, key)) {
            rows[slot + 1] = rows[slot];
            slot--;
        }
        rows[slot + 1] = value;
    }
}

static void sort_targets(Target rows[], int count, const char *key)
{
    int index;
    for (index = 1; index < count; ++index) {
        Target value = rows[index];
        int slot = index - 1;
        while (slot >= 0 && !target_before(&rows[slot], &value, key)) {
            rows[slot + 1] = rows[slot];
            slot--;
        }
        rows[slot + 1] = value;
    }
}

int srch_filter_agents(const Registry *registry, const char *status,
                       const char *sort_key, int64_t limit, Agent rows[])
{
    bool valid_sort = strcmp(sort_key, "id") == 0 ||
                      strcmp(sort_key, "score") == 0 ||
                      strcmp(sort_key, "skill") == 0 ||
                      strcmp(sort_key, "stealth") == 0 ||
                      strcmp(sort_key, "strikes") == 0;
    int count;
    if (!status_valid(status) || !valid_sort) {
        return -1;
    }
    count = 0;
    if (strcmp(status, "eliminated") != 0) {
        int index;
        for (index = 0; index < registry->agent_count; ++index) {
            rows[count++] = registry->agents[index];
        }
    }
    sort_agents(rows, count, sort_key);
    if ((int64_t)count > limit) {
        count = (int)limit;
    }
    return count;
}

int srch_filter_targets(const Registry *registry, const char *status,
                        const char *sort_key, int64_t limit, Target rows[])
{
    bool valid_sort = strcmp(sort_key, "id") == 0 ||
                      strcmp(sort_key, "guard") == 0 ||
                      strcmp(sort_key, "value") == 0 ||
                      strcmp(sort_key, "status") == 0;
    int count = 0;
    int index;
    if (!status_valid(status) || !valid_sort) {
        return -1;
    }
    for (index = 0; index < registry->target_count; ++index) {
        const Target *target = &registry->targets[index];
        if (strcmp(status, "active") == 0 && !target->active) {
            continue;
        }
        if (strcmp(status, "eliminated") == 0 && target->active) {
            continue;
        }
        rows[count++] = *target;
    }
    sort_targets(rows, count, sort_key);
    if ((int64_t)count > limit) {
        count = (int)limit;
    }
    return count;
}

static bool leader_before(const Agent *left, const Agent *right)
{
    if (left->score != right->score) {
        return left->score > right->score;
    }
    if (left->strikes != right->strikes) {
        return left->strikes > right->strikes;
    }
    return strcmp(left->agent_id, right->agent_id) < 0;
}

int srch_leaderboard(const Registry *registry, int64_t limit, Agent rows[])
{
    int count = 0;
    int index;
    for (index = 0; index < registry->agent_count; ++index) {
        rows[count++] = registry->agents[index];
    }
    for (index = 1; index < count; ++index) {
        Agent value = rows[index];
        int slot = index - 1;
        while (slot >= 0 && !leader_before(&rows[slot], &value)) {
            rows[slot + 1] = rows[slot];
            slot--;
        }
        rows[slot + 1] = value;
    }
    if ((int64_t)count > limit) {
        count = (int)limit;
    }
    return count;
}
