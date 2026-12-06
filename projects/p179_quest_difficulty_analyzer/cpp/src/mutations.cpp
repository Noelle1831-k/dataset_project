#include "app.hpp"

std::string addQuest(Roster &roster, UndoStack &undo, const std::string &qid,
                     int enemy, int skill, int time, Quest &created) {
    if (static_cast<int>(roster.items.size()) >= MAX_QUESTS) {
        return ERR_FULL;
    }
    if (rosterFind(roster, qid) != NULL) {
        return ERR_DUP;
    }
    if (!validValues(enemy, skill, time)) {
        return ERR_RANGE;
    }
    Quest quest;
    quest.qid = qid;
    quest.enemy = enemy;
    quest.skill = skill;
    quest.time = time;
    historyRecord(undo, "ADD", quest);
    rosterInsert(roster, quest);
    created = quest;
    return "OK";
}

std::string updateQuest(Roster &roster, UndoStack &undo, const std::string &qid,
                        int enemy, int skill, int time, Quest &changed) {
    const Quest *previous = rosterFind(roster, qid);
    if (previous == NULL) {
        return ERR_MISS;
    }
    if (!validValues(enemy, skill, time)) {
        return ERR_RANGE;
    }
    historyRecord(undo, "UPDATE", *previous);
    Quest next;
    next.qid = qid;
    next.enemy = enemy;
    next.skill = skill;
    next.time = time;
    rosterInsert(roster, next);
    changed = next;
    return "OK";
}

std::string deleteQuest(Roster &roster, UndoStack &undo, const std::string &qid) {
    const Quest *previous = rosterFind(roster, qid);
    if (previous == NULL) {
        return ERR_MISS;
    }
    historyRecord(undo, "DEL", *previous);
    rosterErase(roster, qid);
    return "OK";
}
