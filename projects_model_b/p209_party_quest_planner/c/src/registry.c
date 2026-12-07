#include "common.h"

Member *reg_member(State *state, const char *id)
{
    int i;
    for (i = 0; i < state->member_count; i += 1) {
        if (strcmp(state->members[i].id, id) == 0) {
            return &state->members[i];
        }
    }
    return NULL;
}

Quest *reg_quest(State *state, const char *id)
{
    int i;
    for (i = 0; i < state->quest_count; i += 1) {
        if (strcmp(state->quests[i].id, id) == 0) {
            return &state->quests[i];
        }
    }
    return NULL;
}

RoleCounts reg_role_counts(const State *state)
{
    RoleCounts counts = {0, 0, 0, 0};
    int i;
    for (i = 0; i < state->member_count; i += 1) {
        const char *role = state->members[i].role;
        if (strcmp(role, "tank") == 0) {
            counts.tank += 1;
        } else if (strcmp(role, "healer") == 0) {
            counts.healer += 1;
        } else if (strcmp(role, "dps") == 0) {
            counts.dps += 1;
        } else if (strcmp(role, "support") == 0) {
            counts.support += 1;
        }
    }
    return counts;
}

int64_t reg_member_active(const State *state, const char *member_id)
{
    int64_t total = 0;
    int i;
    int j;
    for (i = 0; i < state->quest_count; i += 1) {
        const Quest *quest = &state->quests[i];
        if (strcmp(quest->status, "active") != 0) {
            continue;
        }
        for (j = 0; j < quest->team_count; j += 1) {
            if (strcmp(quest->team[j], member_id) == 0) {
                total += 1;
                break;
            }
        }
    }
    return total;
}

StatusCounts reg_status_counts(const State *state)
{
    StatusCounts counts = {0, 0, 0};
    int i;
    for (i = 0; i < state->quest_count; i += 1) {
        const char *status = state->quests[i].status;
        if (strcmp(status, "open") == 0) {
            counts.open += 1;
        } else if (strcmp(status, "active") == 0) {
            counts.active += 1;
        } else if (strcmp(status, "done") == 0) {
            counts.done += 1;
        }
    }
    return counts;
}

int reg_member_rows(const State *state, MemberRow *rows)
{
    int i;
    int count = 0;
    for (i = 0; i < state->member_count; i += 1) {
        const Member *item = &state->members[i];
        MemberRow *row = &rows[count];
        memset(row, 0, sizeof(*row));
        strcpy(row->id, item->id);
        strcpy(row->name, item->name);
        strcpy(row->role, item->role);
        row->slot = item->slot;
        row->points = item->points;
        row->completed = item->completed;
        row->active = reg_member_active(state, item->id);
        count += 1;
    }
    return count;
}

int reg_quest_rows(const State *state, QuestRow *rows)
{
    int i;
    int count = 0;
    for (i = 0; i < state->quest_count; i += 1) {
        const Quest *item = &state->quests[i];
        QuestRow *row = &rows[count];
        int j;
        memset(row, 0, sizeof(*row));
        strcpy(row->id, item->id);
        strcpy(row->title, item->title);
        strcpy(row->status, item->status);
        row->difficulty = item->difficulty;
        row->reward = item->reward;
        row->required = item->required;
        row->progress = item->progress;
        row->pct = dom_quest_pct(item);
        row->team_count = item->team_count;
        for (j = 0; j < item->team_count; j += 1) {
            strcpy(row->team[j], item->team[j]);
        }
        row->rank = dom_status_rank(item->status);
        count += 1;
    }
    return count;
}
