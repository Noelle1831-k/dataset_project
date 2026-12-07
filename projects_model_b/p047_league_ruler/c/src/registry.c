#include "common.h"

void reg_init(Registry *registry) {
    memset(registry, 0, sizeof(*registry));
}

int64_t reg_team_count(const Registry *registry) {
    return (int64_t)registry->team_count;
}

int64_t reg_contract_count(const Registry *registry) {
    return (int64_t)registry->contract_count;
}

StatusCode reg_add_team(Registry *registry, const Team *team) {
    if (registry->team_count >= MAX_TEAMS) {
        return ST_POLICY;
    }
    if (reg_find_team(registry, team->team_id) != NULL) {
        return ST_DUPLICATE;
    }
    registry->teams[registry->team_count] = *team;
    registry->team_count++;
    return ST_OK;
}

Team *reg_find_team(Registry *registry, const char *team_id) {
    int index = 0;
    for (index = 0; index < registry->team_count; ++index) {
        if (strcmp(registry->teams[index].team_id, team_id) == 0) {
            return &registry->teams[index];
        }
    }
    return NULL;
}

const Team *reg_find_team_const(const Registry *registry, const char *team_id) {
    int index = 0;
    for (index = 0; index < registry->team_count; ++index) {
        if (strcmp(registry->teams[index].team_id, team_id) == 0) {
            return &registry->teams[index];
        }
    }
    return NULL;
}

bool reg_has_contract(const Registry *registry, const char *player_id) {
    int index = 0;
    for (index = 0; index < registry->contract_count; ++index) {
        if (strcmp(registry->contracts[index].player_id, player_id) == 0) {
            return true;
        }
    }
    return false;
}

StatusCode reg_add_contract(Registry *registry, const Contract *contract) {
    Team *team = reg_find_team(registry, contract->team_id);
    if (team == NULL) {
        return ST_NOT_FOUND;
    }
    if (reg_has_contract(registry, contract->player_id)) {
        return ST_DUPLICATE;
    }
    if (registry->contract_count >= MAX_PLAYERS) {
        return ST_POLICY;
    }
    if (team->players >= MAX_PLAYERS_PER_TEAM) {
        return ST_POLICY;
    }
    if (contract->salary > team->budget) {
        return ST_POLICY;
    }
    dom_apply_contract(team, contract);
    registry->contracts[registry->contract_count] = *contract;
    registry->contract_count++;
    return ST_OK;
}

int reg_team_contracts(const Registry *registry, const char *team_id,
                       Contract *out, int capacity) {
    int count = 0;
    int index = 0;
    int position = 0;
    for (index = 0; index < registry->contract_count; ++index) {
        if (strcmp(registry->contracts[index].team_id, team_id) != 0) {
            continue;
        }
        if (count >= capacity) {
            break;
        }
        out[count] = registry->contracts[index];
        count++;
    }
    for (index = 1; index < count; ++index) {
        Contract item = out[index];
        position = index;
        while (position > 0 &&
               strcmp(out[position - 1].player_id, item.player_id) > 0) {
            out[position] = out[position - 1];
            position--;
        }
        out[position] = item;
    }
    return count;
}

void reg_restore(Registry *registry, const Registry *snapshot) {
    *registry = *snapshot;
}

void reg_record_match(Registry *registry, int64_t total_goals) {
    registry->matches++;
    registry->goals += total_goals;
}
