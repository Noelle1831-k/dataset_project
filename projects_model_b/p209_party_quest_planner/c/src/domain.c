#include "common.h"

void dom_reset(State *state)
{
    memset(state, 0, sizeof(*state));
    state->next_slot = 1;
    strcpy(state->party, "");
}

bool dom_add_member(State *state, const char *id, const char *name,
                    const char *role, int slot)
{
    Member *item;
    if (state->member_count >= MAX_MEMBERS) {
        return false;
    }
    item = &state->members[state->member_count];
    strncpy(item->id, id, sizeof(item->id) - 1);
    item->id[sizeof(item->id) - 1] = '\0';
    strncpy(item->name, name, sizeof(item->name) - 1);
    item->name[sizeof(item->name) - 1] = '\0';
    strncpy(item->role, role, sizeof(item->role) - 1);
    item->role[sizeof(item->role) - 1] = '\0';
    item->slot = slot;
    item->points = 0;
    item->completed = 0;
    state->member_count += 1;
    state->next_slot = slot + 1;
    return true;
}

bool dom_add_quest(State *state, const char *id, const char *title,
                   int difficulty, int64_t reward)
{
    Quest *item;
    if (state->quest_count >= MAX_QUESTS) {
        return false;
    }
    item = &state->quests[state->quest_count];
    memset(item, 0, sizeof(*item));
    strncpy(item->id, id, sizeof(item->id) - 1);
    strncpy(item->title, title, sizeof(item->title) - 1);
    item->difficulty = difficulty;
    item->reward = reward;
    item->required = (int64_t)difficulty * 100;
    item->progress = 0;
    strcpy(item->status, "open");
    item->team_count = 0;
    state->quest_count += 1;
    return true;
}

int64_t dom_quest_pct(const Quest *quest)
{
    int64_t value;
    if (quest->required <= 0) {
        return 0;
    }
    value = quest->progress * 10000 / quest->required;
    if (value < 0) {
        value = 0;
    }
    if (value > 10000) {
        value = 10000;
    }
    return value;
}

int dom_status_rank(const char *status)
{
    if (strcmp(status, "active") == 0) {
        return 0;
    }
    if (strcmp(status, "open") == 0) {
        return 1;
    }
    if (strcmp(status, "done") == 0) {
        return 2;
    }
    return 99;
}
