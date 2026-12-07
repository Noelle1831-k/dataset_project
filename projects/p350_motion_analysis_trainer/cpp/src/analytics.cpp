#include "app.hpp"

Stats summarize(const std::vector<Record> &records) {
    Stats stats;
    stats.count = 0;
    stats.sumFrames = 0;
    stats.mean = 0;
    stats.median = 0;
    stats.low = 0;
    stats.high = 0;
    stats.outliers = 0;
    int count = (int)records.size();
    if (count == 0) {
        return stats;
    }
    std::vector<int> scores = collectScores(records);
    std::sort(scores.begin(), scores.end());
    int totalScore = 0;
    int totalFrames = 0;
    for (int i = 0; i < count; i += 1) {
        totalScore += records[i].score;
        totalFrames += records[i].frames;
    }
    stats.count = count;
    stats.sumFrames = totalFrames;
    stats.mean = totalScore / count;
    if (count % 2 == 0) {
        stats.median = (scores[count / 2 - 1] + scores[count / 2]) / 2;
    } else {
        stats.median = scores[count / 2];
    }
    stats.low = scores[0];
    stats.high = scores[count - 1];
    for (int i = 0; i < count; i += 1) {
        int delta = scores[i] - stats.mean;
        if (delta < 0) {
            delta = -delta;
        }
        if (delta > OUTLIER_DELTA) {
            stats.outliers += 1;
        }
    }
    return stats;
}

std::string formatStats(const Stats &stats) {
    return "STATS " + std::to_string(stats.count) + " " + std::to_string(stats.sumFrames) + " " +
           std::to_string(stats.mean) + " " + std::to_string(stats.median) + " " +
           std::to_string(stats.low) + " " + std::to_string(stats.high) + " " +
           std::to_string(stats.outliers);
}

DrillPlan planDrill(const std::vector<Record> &records, int budget) {
    std::vector<Record> items = records;
    std::sort(items.begin(), items.end(), [](const Record &left, const Record &right) {
        return left.id < right.id;
    });
    int n = (int)items.size();
    int width = budget + 1;
    std::vector<std::vector<int> > values(n + 1, std::vector<int>(width, 0));
    std::vector<std::vector<int> > counts(n + 1, std::vector<int>(width, 0));
    for (int i = 1; i <= n; i += 1) {
        int cost = items[i - 1].frames / 100 + 1;
        int score = items[i - 1].score;
        for (int cap = 0; cap < width; cap += 1) {
            int bestValue = values[i - 1][cap];
            int bestCount = counts[i - 1][cap];
            if (cap >= cost) {
                int candValue = values[i - 1][cap - cost] + score;
                int candCount = counts[i - 1][cap - cost] + 1;
                if (candValue > bestValue || (candValue == bestValue && candCount < bestCount)) {
                    bestValue = candValue;
                    bestCount = candCount;
                }
            }
            values[i][cap] = bestValue;
            counts[i][cap] = bestCount;
        }
    }
    DrillPlan plan;
    plan.value = values[n][budget];
    int cap = budget;
    for (int i = n; i >= 1; i -= 1) {
        int cost = items[i - 1].frames / 100 + 1;
        int score = items[i - 1].score;
        if (cap < cost) {
            continue;
        }
        int candValue = values[i - 1][cap - cost] + score;
        int candCount = counts[i - 1][cap - cost] + 1;
        if (candValue == values[i][cap] && candCount == counts[i][cap]) {
            plan.chosen.push_back(items[i - 1].id);
            cap -= cost;
        }
    }
    std::reverse(plan.chosen.begin(), plan.chosen.end());
    return plan;
}

std::string formatDrill(const DrillPlan &plan) {
    if (plan.chosen.empty()) {
        return "DRILL 0 0 -";
    }
    std::string ids;
    for (std::size_t i = 0; i < plan.chosen.size(); i += 1) {
        if (i > 0) {
            ids += ",";
        }
        ids += std::to_string(plan.chosen[i]);
    }
    return "DRILL " + std::to_string(plan.value) + " " +
           std::to_string((int)plan.chosen.size()) + " " + ids;
}
