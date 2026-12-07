#include "app.hpp"
#include <algorithm>

namespace qc {

namespace {

bool rankBefore(Quest *left, Quest *right) {
    int leftProgress = progressBp(*left);
    int rightProgress = progressBp(*right);
    if (leftProgress != rightProgress) {
        return leftProgress > rightProgress;
    }
    if (left->reward != right->reward) {
        return left->reward > right->reward;
    }
    return left->id < right->id;
}

}

std::vector<std::string> rankLines(State &state, int limit) {
    std::vector<Quest *> items = allQuests(state);
    std::sort(items.begin(), items.end(), rankBefore);
    int chosen = limit;
    if (chosen > static_cast<int>(items.size())) {
        chosen = static_cast<int>(items.size());
    }
    std::vector<std::string> lines;
    lines.push_back("RANK " + std::to_string(chosen));
    for (int i = 0; i < chosen; i += 1) {
        Quest *quest = items[i];
        lines.push_back("R " + std::to_string(i + 1) + " " +
                        std::to_string(quest->id) + " " +
                        std::to_string(progressBp(*quest)) + " " +
                        std::to_string(quest->reward) + " " + quest->title);
    }
    return lines;
}

}
