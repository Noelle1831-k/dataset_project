#include "common.h"

void reg_init(Registry *registry)
{
    memset(registry, 0, sizeof(*registry));
}

const char *reg_add_agent(Registry *registry, const Agent *agent)
{
    int index;
    if (registry->agent_count >= MAX_AGENTS) {
        return "LIMIT";
    }
    if (reg_find_agent(registry, agent->agent_id) >= 0) {
        return "DUPLICATE";
    }
    index = registry->agent_count;
    registry->agents[index] = *agent;
    registry->agent_count++;
    return NULL;
}

const char *reg_add_target(Registry *registry, const Target *target)
{
    int index;
    if (registry->target_count >= MAX_TARGETS) {
        return "LIMIT";
    }
    if (reg_find_target(registry, target->target_id) >= 0) {
        return "DUPLICATE";
    }
    index = registry->target_count;
    registry->targets[index] = *target;
    registry->target_count++;
    return NULL;
}

int reg_find_agent(const Registry *registry, const char *id)
{
    int index;
    for (index = 0; index < registry->agent_count; ++index) {
        if (strcmp(registry->agents[index].agent_id, id) == 0) {
            return index;
        }
    }
    return -1;
}

int reg_find_target(const Registry *registry, const char *id)
{
    int index;
    for (index = 0; index < registry->target_count; ++index) {
        if (strcmp(registry->targets[index].target_id, id) == 0) {
            return index;
        }
    }
    return -1;
}

Agent *reg_agent_mut(Registry *registry, const char *id)
{
    int index = reg_find_agent(registry, id);
    return index < 0 ? NULL : &registry->agents[index];
}

Target *reg_target_mut(Registry *registry, const char *id)
{
    int index = reg_find_target(registry, id);
    return index < 0 ? NULL : &registry->targets[index];
}

bool reg_remove_agent(Registry *registry, const char *id)
{
    int index = reg_find_agent(registry, id);
    if (index < 0) {
        return false;
    }
    if (index + 1 < registry->agent_count) {
        memmove(&registry->agents[index], &registry->agents[index + 1],
                (size_t)(registry->agent_count - index - 1) * sizeof(Agent));
    }
    registry->agent_count--;
    return true;
}

bool reg_remove_target(Registry *registry, const char *id)
{
    int index = reg_find_target(registry, id);
    if (index < 0) {
        return false;
    }
    if (index + 1 < registry->target_count) {
        memmove(&registry->targets[index], &registry->targets[index + 1],
                (size_t)(registry->target_count - index - 1) * sizeof(Target));
    }
    registry->target_count--;
    return true;
}

int64_t reg_agent_count(const Registry *registry)
{
    return registry->agent_count;
}

int64_t reg_target_count(const Registry *registry)
{
    return registry->target_count;
}

int64_t reg_active_targets(const Registry *registry)
{
    int index;
    int64_t total = 0;
    for (index = 0; index < registry->target_count; ++index) {
        if (registry->targets[index].active) {
            total++;
        }
    }
    return total;
}

int64_t reg_eliminated_targets(const Registry *registry)
{
    int index;
    int64_t total = 0;
    for (index = 0; index < registry->target_count; ++index) {
        if (!registry->targets[index].active) {
            total++;
        }
    }
    return total;
}

int64_t reg_total_score(const Registry *registry)
{
    int index;
    int64_t total = 0;
    for (index = 0; index < registry->agent_count; ++index) {
        total += registry->agents[index].score;
    }
    return total;
}
