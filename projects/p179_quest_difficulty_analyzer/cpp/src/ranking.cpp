#include "app.hpp"

bool rankLess(const Quest &left, const Quest &right) {
    int leftScore = questScore(left);
    int rightScore = questScore(right);
    if (leftScore != rightScore) {
        return leftScore > rightScore;
    }
    return left.qid < right.qid;
}

std::vector<Quest> rankedQuests(const Roster &roster, int width, const std::string &grade) {
    std::vector<Quest> candidates = filteredQuests(roster, grade);
    std::sort(candidates.begin(), candidates.end(), rankLess);
    if (static_cast<int>(candidates.size()) > width) {
        candidates.resize(static_cast<std::size_t>(width));
    }
    return candidates;
}

std::vector<std::string> topLines(const Roster &roster, int width, const std::string &grade) {
    std::vector<Quest> selected = rankedQuests(roster, width, grade);
    std::vector<std::string> lines;
    std::ostringstream header;
    header << "TOP " << selected.size();
    lines.push_back(header.str());
    int rank = 1;
    for (std::size_t i = 0; i < selected.size(); ++i) {
        int score = questScore(selected[i]);
        std::ostringstream row;
        row << rank << " " << selected[i].qid << " " << score
            << " " << questGrade(score);
        lines.push_back(row.str());
        ++rank;
    }
    return lines;
}
