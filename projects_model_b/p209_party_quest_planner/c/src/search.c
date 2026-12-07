#include "common.h"

static const char *row_role(const State *state, const char *id)
{
    int i;
    for (i = 0; i < state->member_count; i += 1) {
        if (strcmp(state->members[i].id, id) == 0) {
            return state->members[i].role;
        }
    }
    return "";
}

int srch_filter_quests(const QuestRow *input, int count, const State *state,
                       const char *status, const char *role, int min_difficulty,
                       QuestRow *output)
{
    int i;
    int selected = 0;
    for (i = 0; i < count; i += 1) {
        const QuestRow *row = &input[i];
        bool matched;
        int j;
        if (status != NULL && status[0] != '\0' && strcmp(row->status, status) != 0) {
            continue;
        }
        if (min_difficulty >= 0 && row->difficulty < min_difficulty) {
            continue;
        }
        if (role != NULL && role[0] != '\0') {
            matched = false;
            for (j = 0; j < row->team_count; j += 1) {
                if (strcmp(row_role(state, row->team[j]), role) == 0) {
                    matched = true;
                    break;
                }
            }
            if (!matched) {
                continue;
            }
        }
        output[selected] = *row;
        selected += 1;
    }
    return selected;
}

int srch_filter_members(const MemberRow *input, int count, const char *role,
                        int64_t min_points, MemberRow *output)
{
    int i;
    int selected = 0;
    for (i = 0; i < count; i += 1) {
        const MemberRow *row = &input[i];
        if (role != NULL && role[0] != '\0' && strcmp(row->role, role) != 0) {
            continue;
        }
        if (min_points >= 0 && row->points < min_points) {
            continue;
        }
        output[selected] = *row;
        selected += 1;
    }
    return selected;
}

static bool quest_before(const QuestRow *left, const QuestRow *right,
                         const char *mode)
{
    if (strcmp(mode, "reward") == 0 && left->reward != right->reward) {
        return left->reward > right->reward;
    }
    if (strcmp(mode, "progress") == 0 && left->pct != right->pct) {
        return left->pct > right->pct;
    }
    if (strcmp(mode, "difficulty") == 0 && left->difficulty != right->difficulty) {
        return left->difficulty > right->difficulty;
    }
    if (strcmp(mode, "status") == 0 && left->rank != right->rank) {
        return left->rank < right->rank;
    }
    return strcmp(left->id, right->id) < 0;
}

static bool member_before(const MemberRow *left, const MemberRow *right,
                          const char *mode)
{
    if (strcmp(mode, "points") == 0 && left->points != right->points) {
        return left->points > right->points;
    }
    if (strcmp(mode, "completed") == 0 && left->completed != right->completed) {
        return left->completed > right->completed;
    }
    if (strcmp(mode, "active") == 0 && left->active != right->active) {
        return left->active > right->active;
    }
    return strcmp(left->id, right->id) < 0;
}

void srch_sort_quests(QuestRow *rows, int count, const char *mode)
{
    int i;
    for (i = 1; i < count; i += 1) {
        QuestRow key = rows[i];
        int j = i - 1;
        while (j >= 0 && !quest_before(&rows[j], &key, mode)) {
            rows[j + 1] = rows[j];
            j -= 1;
        }
        rows[j + 1] = key;
    }
}

void srch_sort_members(MemberRow *rows, int count, const char *mode)
{
    int i;
    for (i = 1; i < count; i += 1) {
        MemberRow key = rows[i];
        int j = i - 1;
        while (j >= 0 && !member_before(&rows[j], &key, mode)) {
            rows[j + 1] = rows[j];
            j -= 1;
        }
        rows[j + 1] = key;
    }
}

int srch_bound(int count, int limit)
{
    if (limit <= 0 || limit >= count) {
        return count;
    }
    return limit;
}
