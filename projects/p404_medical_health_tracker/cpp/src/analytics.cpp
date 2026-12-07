#include "app.hpp"

namespace app {

long long medianValue(std::vector<long long> values) {
    std::sort(values.begin(), values.end());
    std::size_t size = values.size();
    if (size == 0) {
        return 0;
    }
    std::size_t middle = size / 2;
    if (size % 2 == 1) {
        return values[middle];
    }
    return (values[middle - 1] + values[middle]) / 2;
}

static Record pickExtreme(const std::vector<Record> &rows, bool wantBest) {
    Record chosen = rows[0];
    for (std::size_t i = 1; i < rows.size(); ++i) {
        int score = rows[i].score();
        int chosenScore = chosen.score();
        if (wantBest) {
            if (score > chosenScore ||
                (score == chosenScore && rows[i].id < chosen.id)) {
                chosen = rows[i];
            }
        } else {
            if (score < chosenScore ||
                (score == chosenScore && rows[i].id < chosen.id)) {
                chosen = rows[i];
            }
        }
    }
    return chosen;
}

std::vector<std::string> cmdStats(
        State &state, const std::vector<std::string> &args) {
    if (args.size() != 2) {
        return {"ERR ARG"};
    }
    long long start = 0;
    long long end = 0;
    if (!parseDate(args[0], start) || !parseDate(args[1], end)) {
        return {"ERR DATE"};
    }
    if (start > end) {
        return {"ERR RANGE"};
    }
    std::vector<Record> rows = selectRange(state, start, end);
    if (rows.empty()) {
        return {"STATS 0"};
    }
    long long totalSteps = 0;
    long long totalSleep = 0;
    long long totalCalories = 0;
    long long totalStress = 0;
    long long totalScore = 0;
    std::vector<long long> stepValues;
    for (const Record &item : rows) {
        totalSteps += item.steps;
        totalSleep += item.sleep;
        totalCalories += item.calories;
        totalStress += item.stress;
        totalScore += item.score();
        stepValues.push_back(item.steps);
    }
    long long count = static_cast<long long>(rows.size());
    long long averageSteps = totalSteps / count;
    long long averageScore = totalScore / count;
    long long outliers = 0;
    for (const Record &item : rows) {
        if (item.steps * 2LL > averageSteps * 3LL) {
            outliers += 1;
        }
    }
    Record best = pickExtreme(rows, true);
    Record worst = pickExtreme(rows, false);
    std::vector<std::string> lines;
    lines.push_back("STATS " + std::to_string(count));
    lines.push_back("TOTAL steps " + std::to_string(totalSteps));
    lines.push_back("TOTAL sleep " + std::to_string(totalSleep));
    lines.push_back("TOTAL calories " + std::to_string(totalCalories));
    lines.push_back("TOTAL stress " + std::to_string(totalStress));
    lines.push_back("AVG steps " + std::to_string(averageSteps));
    lines.push_back("AVG score " + std::to_string(averageScore));
    lines.push_back("MEDIAN steps " + std::to_string(medianValue(stepValues)));
    lines.push_back("OUTLIERS steps " + std::to_string(outliers));
    lines.push_back("BEST score " + std::to_string(best.id) + " " +
                    std::to_string(best.score()));
    lines.push_back("WORST score " + std::to_string(worst.id) + " " +
                    std::to_string(worst.score()));
    return lines;
}

}
