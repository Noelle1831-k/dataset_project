#include "app.h"

int quest_score(const Quest *quest) {
    int pressure = 300 - quest->time;
    if (pressure < 0) {
        pressure = 0;
    }
    return quest->enemy * 4 + quest->skill * 3 + pressure;
}

char quest_grade(int score) {
    if (score >= 850) {
        return 'S';
    } else if (score >= 700) {
        return 'A';
    } else if (score >= 550) {
        return 'B';
    } else if (score >= 400) {
        return 'C';
    }
    return 'D';
}

int valid_values(int enemy, int skill, int time) {
    return in_param_range(enemy, skill, time);
}

int roster_find(const Roster *roster, const char *qid) {
    int index = 0;
    while (index < roster->count) {
        if (strcmp(roster->items[index].qid, qid) == 0) {
            return index;
        }
        ++index;
    }
    return -1;
}

void roster_insert(Roster *roster, const Quest *quest) {
    int index = roster_find(roster, quest->qid);
    if (index >= 0) {
        roster->items[index] = *quest;
        return;
    }
    if (roster->count < MAX_QUESTS) {
        roster->items[roster->count] = *quest;
        roster->count += 1;
    }
}

int roster_erase(Roster *roster, const char *qid) {
    int index = roster_find(roster, qid);
    if (index < 0) {
        return 0;
    }
    int cursor = index;
    while (cursor + 1 < roster->count) {
        roster->items[cursor] = roster->items[cursor + 1];
        ++cursor;
    }
    roster->count -= 1;
    return 1;
}
