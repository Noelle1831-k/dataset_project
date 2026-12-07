#include "app.hpp"

#include <algorithm>
#include <iostream>

const std::vector<std::string> GRADES = {"TRIVIAL", "EASY", "NORMAL", "HARD", "BRUTAL"};
constexpr long long THRESHOLDS[4] = {20, 40, 60, 80};

long long computeDifficulty(const Quest &quest) {
    long long risk = quest.enemy * 3 + quest.skills * 7;
    long long slack = quest.timeLimit - 100;
    long long penalty = 0;
    if (slack < 0) {
        penalty = (-slack) * 2;
    }
    long long raw = risk + penalty;
    return (raw + 5) / 10;
}

std::string gradeOf(long long difficulty) {
    int index = 0;
    while (index < 4) {
        if (difficulty < THRESHOLDS[index]) {
            return GRADES[index];
        }
        index += 1;
    }
    return GRADES[GRADES.size() - 1];
}

int gradeIndex(const std::string &name) {
    int index = 0;
    for (const std::string &grade : GRADES) {
        if (grade == name) {
            return index;
        }
        index += 1;
    }
    return -1;
}

void rankEntries(std::vector<RankEntry> &entries, long long limit) {
    std::sort(entries.begin(), entries.end(), [](const RankEntry &left, const RankEntry &right) {
        if (left.difficulty != right.difficulty) {
            return left.difficulty > right.difficulty;
        }
        return left.quest->qid < right.quest->qid;
    });
    if (static_cast<long long>(entries.size()) > limit) {
        entries.resize(static_cast<std::size_t>(limit));
    }
}

void cmdRate(Store &store, const std::vector<std::string> &args) {
    if (args.size() != 1) {
        std::cout << "ERR BAD_ARGS\n";
        return;
    }
    Quest *quest = store.findActive(args[0]);
    if (quest == nullptr) {
        std::cout << "ERR NO_ENTRY\n";
        return;
    }
    long long difficulty = computeDifficulty(*quest);
    std::cout << "RATE " << quest->qid << " " << difficulty << " " << gradeOf(difficulty) << "\n";
}
