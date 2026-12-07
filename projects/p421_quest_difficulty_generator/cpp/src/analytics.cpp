#include "app.hpp"

#include <algorithm>

std::vector<int> collect_scores(Store &store) {
    std::vector<int> scores;
    std::vector<Quest> quests = store.values();
    for (size_t i = 0; i < quests.size(); i += 1) {
        scores.push_back(quest_score(quests[i]));
    }
    return scores;
}

int median_of(std::vector<int> scores) {
    int count = static_cast<int>(scores.size());
    if (count == 0) {
        return 0;
    }
    int middle = count / 2;
    if (count % 2 == 1) {
        return scores[static_cast<size_t>(middle)];
    }
    return (scores[static_cast<size_t>(middle - 1)] + scores[static_cast<size_t>(middle)]) / 2;
}

std::string stats_report(Store &store) {
    std::vector<Quest> quests = store.values();
    int count = static_cast<int>(quests.size());
    std::vector<int> scores = collect_scores(store);
    std::sort(scores.begin(), scores.end());
    int total = 0;
    for (size_t i = 0; i < scores.size(); i += 1) {
        total += scores[i];
    }
    int average = count > 0 ? total / count : 0;
    int median = median_of(scores);
    int minimum = count > 0 ? scores.front() : 0;
    int maximum = count > 0 ? scores.back() : 0;
    int easy = 0;
    int normal = 0;
    int hard = 0;
    int epic = 0;
    for (size_t i = 0; i < quests.size(); i += 1) {
        std::string grade = grade_for(quest_score(quests[i]));
        if (grade == "Easy") {
            easy += 1;
        } else if (grade == "Normal") {
            normal += 1;
        } else if (grade == "Hard") {
            hard += 1;
        } else {
            epic += 1;
        }
    }
    return "OK STATS count=" + std::to_string(count) + " total=" + std::to_string(total) +
           " avg=" + std::to_string(average) + " median=" + std::to_string(median) +
           " min=" + std::to_string(minimum) + " max=" + std::to_string(maximum) +
           " easy=" + std::to_string(easy) + " normal=" + std::to_string(normal) +
           " hard=" + std::to_string(hard) + " epic=" + std::to_string(epic);
}
