#include "common.hpp"

using namespace std;
using namespace engine;

State engine::createState() {
    return State{};
}

State engine::cloneState(const State &source) {
    return source;
}

Member engine::buildMember(const string &memberId, const string &name,
                           const string &role, int slot) {
    Member item;
    item.memberId = memberId;
    item.name = name;
    item.role = role;
    item.slot = slot;
    item.points = 0;
    item.completed = 0;
    return item;
}

Quest engine::buildQuest(const string &questId, const string &title,
                         int difficulty, i64 reward) {
    Quest item;
    item.questId = questId;
    item.title = title;
    item.difficulty = difficulty;
    item.reward = reward;
    item.required = static_cast<i64>(difficulty) * 100;
    item.progress = 0;
    item.status = "open";
    return item;
}

i64 engine::questPct(const Quest &quest) {
    if (quest.required <= 0) {
        return 0;
    }
    i64 value = quest.progress * 10000 / quest.required;
    if (value < 0) {
        value = 0;
    }
    if (value > 10000) {
        value = 10000;
    }
    return value;
}

int engine::statusRank(const string &status) {
    if (status == "active") {
        return 0;
    }
    if (status == "open") {
        return 1;
    }
    if (status == "done") {
        return 2;
    }
    return 99;
}
