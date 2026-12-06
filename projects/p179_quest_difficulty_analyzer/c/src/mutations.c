#include "app.h"

static Quest make_quest(const char *qid, int enemy, int skill, int time) {
    Quest quest;
    strcpy(quest.qid, qid);
    quest.enemy = enemy;
    quest.skill = skill;
    quest.time = time;
    return quest;
}

const char *add_quest(Roster *roster, UndoStack *undo, const char *qid,
                      int enemy, int skill, int time, Quest *created) {
    if (roster->count >= MAX_QUESTS) {
        return ERR_FULL;
    }
    if (roster_find(roster, qid) >= 0) {
        return ERR_DUP;
    }
    if (!valid_values(enemy, skill, time)) {
        return ERR_RANGE;
    }
    Quest quest = make_quest(qid, enemy, skill, time);
    history_record(undo, "ADD", &quest);
    roster_insert(roster, &quest);
    *created = quest;
    return STATUS_OK;
}

const char *update_quest(Roster *roster, UndoStack *undo, const char *qid,
                         int enemy, int skill, int time, Quest *changed) {
    int index = roster_find(roster, qid);
    if (index < 0) {
        return ERR_MISS;
    }
    if (!valid_values(enemy, skill, time)) {
        return ERR_RANGE;
    }
    Quest previous = roster->items[index];
    history_record(undo, "UPDATE", &previous);
    Quest next = make_quest(qid, enemy, skill, time);
    roster_insert(roster, &next);
    *changed = next;
    return STATUS_OK;
}

const char *delete_quest(Roster *roster, UndoStack *undo, const char *qid) {
    int index = roster_find(roster, qid);
    if (index < 0) {
        return ERR_MISS;
    }
    Quest previous = roster->items[index];
    history_record(undo, "DEL", &previous);
    roster_erase(roster, qid);
    return STATUS_OK;
}
