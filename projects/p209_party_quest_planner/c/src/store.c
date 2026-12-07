#include "app.h"

const char *ROLE_NAMES[4] = {"TANK", "HEAL", "DPS", "SCOUT"};

const char *role_name(int index) {
    if (index < 0 || index > 3) {
        return "DPS";
    }
    return ROLE_NAMES[index];
}

const char *status_name(int status) {
    if (status == STATUS_DONE) {
        return "DONE";
    }
    if (status == STATUS_OVERDUE) {
        return "OVERDUE";
    }
    return "OPEN";
}

void state_init(State *st) {
    st->tick = 0;
    st->alerts = 0;
    st->nm = 0;
    st->nq = 0;
}

Member *member_find(State *st, int id) {
    int i = 0;
    while (i < st->nm) {
        if (st->members[i].id == id) {
            return &st->members[i];
        }
        i += 1;
    }
    return NULL;
}

Quest *quest_find(State *st, int id) {
    int i = 0;
    while (i < st->nq) {
        if (st->quests[i].id == id) {
            return &st->quests[i];
        }
        i += 1;
    }
    return NULL;
}

int team_power(const State *st, const Quest *quest) {
    int total = 0;
    int i = 0;
    while (i < quest->team_n) {
        int mid = quest->team[i];
        int j = 0;
        while (j < st->nm) {
            if (st->members[j].id == mid) {
                total += st->members[j].power;
                break;
            }
            j += 1;
        }
        i += 1;
    }
    return total;
}

int role_coverage(const State *st, const Quest *quest) {
    int seen[4] = {0, 0, 0, 0};
    int covered = 0;
    int i = 0;
    while (i < quest->team_n) {
        int mid = quest->team[i];
        int j = 0;
        while (j < st->nm) {
            if (st->members[j].id == mid) {
                int r = 0;
                while (r < 4) {
                    if (strcmp(st->members[j].role, ROLE_NAMES[r]) == 0 &&
                        !seen[r]) {
                        seen[r] = 1;
                        covered += 1;
                    }
                    r += 1;
                }
                break;
            }
            j += 1;
        }
        i += 1;
    }
    return covered;
}

void release_team(State *st, Quest *quest) {
    int i = 0;
    while (i < quest->team_n) {
        Member *member = member_find(st, quest->team[i]);
        if (member != NULL) {
            member->quest = 0;
        }
        i += 1;
    }
}
