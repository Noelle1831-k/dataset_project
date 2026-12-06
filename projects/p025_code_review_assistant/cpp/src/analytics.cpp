#include "app.hpp"

StatsSummary analytics_summary(const std::map<int, Entry> &entries) {
    StatsSummary out;
    out.count = (int)entries.size();
    for (int i = 0; i < 5; i++) {
        out.letters[i] = 0;
    }
    out.best_id = -1;
    out.worst_id = -1;
    out.average = 0;
    out.tally = "";
    const char *order = "ABCDF";
    long long total_millis = 0;
    int best_score = 0;
    int worst_score = 0;
    std::map<int, Entry>::const_iterator it;
    for (it = entries.begin(); it != entries.end(); ++it) {
        int score = it->second.report.millis;
        total_millis += score;
        int grade = 0;
        while (grade < 5) {
            if (it->second.report.grade == order[grade]) {
                break;
            }
            grade++;
        }
        if (grade < 5) {
            out.letters[grade] += 1;
        }
        if (out.best_id < 0 || score > best_score || (score == best_score && it->first < out.best_id)) {
            out.best_id = it->first;
            best_score = score;
        }
        if (out.worst_id < 0 || score < worst_score || (score == worst_score && it->first < out.worst_id)) {
            out.worst_id = it->first;
            worst_score = score;
        }
    }
    for (int grade = 0; grade < 5; grade++) {
        if (grade > 0) {
            out.tally += "/";
        }
        out.tally += std::to_string(out.letters[grade]);
    }
    out.average = avg_millis(total_millis, out.count);
    return out;
}
