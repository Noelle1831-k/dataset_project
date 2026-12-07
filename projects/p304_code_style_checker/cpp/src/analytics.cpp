#include "app.hpp"

namespace app {

Evaluation evaluate(const CodeFile &record) {
    int penalty = 0;
    int issues = 0;
    if (record.indent != 2 && record.indent != 4) {
        penalty += 12;
        issues += 1;
    }
    if (record.docs < 10) {
        penalty += 18;
        issues += 1;
    }
    if (record.depth > 4) {
        penalty += std::min(24, (record.depth - 4) * 6);
        issues += 1;
    }
    if (record.unused > 0) {
        penalty += std::min(24, record.unused * 4);
        issues += 1;
    }
    int score = 100 - penalty;
    if (score < 0) {
        score = 0;
    }
    std::string grade = "D";
    if (score >= 90) {
        grade = "A";
    } else if (score >= 75) {
        grade = "B";
    } else if (score >= 60) {
        grade = "C";
    }
    return Evaluation{score, grade, issues};
}

std::string statistics(const Store &store, const std::string &lang_filter) {
    std::vector<CodeFile> rows = select_records(store, lang_filter);
    if (rows.empty()) {
        return "STATS 0 0 0 0 0 0";
    }
    std::vector<int> scores;
    int total = 0;
    int flagged = 0;
    for (const CodeFile &record : rows) {
        Evaluation result = evaluate(record);
        scores.push_back(result.score);
        total += result.score;
        if (result.issues > 0) {
            flagged += 1;
        }
    }
    std::sort(scores.begin(), scores.end());
    int count = static_cast<int>(scores.size());
    int average = total / count;
    int median = scores[(count - 1) / 2];
    int minimum = scores[0];
    int maximum = scores[count - 1];
    std::ostringstream output;
    output << "STATS " << count << " " << average << " " << median << " "
           << minimum << " " << maximum << " " << flagged;
    return output.str();
}

}  // namespace app
