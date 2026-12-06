#include "app.hpp"

std::string rateQuest(const Roster &roster, const std::string &qid) {
    const Quest *quest = rosterFind(roster, qid);
    if (quest == NULL) {
        return ERR_MISS;
    }
    int score = questScore(*quest);
    std::string grade = questGrade(score);
    std::ostringstream out;
    out << "RATE " << quest->qid << " " << score << " " << grade
        << " " << quest->enemy << " " << quest->skill << " " << quest->time;
    return out.str();
}

bool gradeMatches(const Quest &quest, const std::string &grade) {
    if (grade == "ALL") {
        return true;
    }
    return questGrade(questScore(quest)) == grade;
}

std::vector<Quest> filteredQuests(const Roster &roster, const std::string &grade) {
    std::vector<Quest> result;
    std::vector<Quest> rows = rosterSnapshot(roster);
    for (std::size_t i = 0; i < rows.size(); ++i) {
        if (gradeMatches(rows[i], grade)) {
            result.push_back(rows[i]);
        }
    }
    return result;
}
