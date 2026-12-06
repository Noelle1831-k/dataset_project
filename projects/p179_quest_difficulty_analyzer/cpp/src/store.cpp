#include "app.hpp"

int questScore(const Quest &quest) {
    int pressure = 300 - quest.time;
    if (pressure < 0) {
        pressure = 0;
    }
    return quest.enemy * 4 + quest.skill * 3 + pressure;
}

std::string questGrade(int score) {
    if (score >= 850) {
        return "S";
    } else if (score >= 700) {
        return "A";
    } else if (score >= 550) {
        return "B";
    } else if (score >= 400) {
        return "C";
    }
    return "D";
}

bool validValues(int enemy, int skill, int time) {
    return inParamRange(enemy, skill, time);
}

const Quest *rosterFind(const Roster &roster, const std::string &qid) {
    std::map<std::string, Quest>::const_iterator found = roster.items.find(qid);
    if (found == roster.items.end()) {
        return NULL;
    }
    return &found->second;
}

void rosterInsert(Roster &roster, const Quest &quest) {
    roster.items[quest.qid] = quest;
}

bool rosterErase(Roster &roster, const std::string &qid) {
    return roster.items.erase(qid) > 0;
}

std::vector<Quest> rosterSnapshot(const Roster &roster) {
    std::vector<Quest> rows;
    std::map<std::string, Quest>::const_iterator it = roster.items.begin();
    while (it != roster.items.end()) {
        rows.push_back(it->second);
        ++it;
    }
    return rows;
}
