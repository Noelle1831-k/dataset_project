#include "common.hpp"

using namespace std;
using namespace engine;

Repository::Repository(State *state) : state_(state) {}

void Repository::bind(State *state) {
    state_ = state;
}

Member *Repository::member(const string &memberId) {
    auto found = state_->members.find(memberId);
    if (found == state_->members.end()) {
        return nullptr;
    }
    return &found->second;
}

Quest *Repository::quest(const string &questId) {
    auto found = state_->quests.find(questId);
    if (found == state_->quests.end()) {
        return nullptr;
    }
    return &found->second;
}

void Repository::addMember(const Member &item) {
    state_->members[item.memberId] = item;
    state_->nextSlot = item.slot + 1;
}

void Repository::addQuest(const Quest &item) {
    state_->quests[item.questId] = item;
}

RoleCounts Repository::roleCounts() const {
    RoleCounts counts;
    for (const auto &pair : state_->members) {
        const string &role = pair.second.role;
        if (role == "tank") {
            counts.tank += 1;
        } else if (role == "healer") {
            counts.healer += 1;
        } else if (role == "dps") {
            counts.dps += 1;
        } else if (role == "support") {
            counts.support += 1;
        }
    }
    return counts;
}

i64 Repository::memberActive(const string &memberId) const {
    i64 total = 0;
    for (const auto &pair : state_->quests) {
        const Quest &item = pair.second;
        if (item.status != "active") {
            continue;
        }
        if (find(item.team.begin(), item.team.end(), memberId) != item.team.end()) {
            total += 1;
        }
    }
    return total;
}

StatusCounts Repository::statusCounts() const {
    StatusCounts counts;
    for (const auto &pair : state_->quests) {
        const Quest &item = pair.second;
        if (item.status == "open") {
            counts.open += 1;
        } else if (item.status == "active") {
            counts.active += 1;
        } else if (item.status == "done") {
            counts.done += 1;
        }
    }
    return counts;
}

vector<MemberRow> Repository::memberRows() const {
    vector<MemberRow> rows;
    for (const auto &pair : state_->members) {
        const Member &item = pair.second;
        MemberRow row;
        row.id = item.memberId;
        row.name = item.name;
        row.role = item.role;
        row.slot = item.slot;
        row.points = item.points;
        row.completed = item.completed;
        row.active = memberActive(item.memberId);
        rows.push_back(row);
    }
    return rows;
}

vector<QuestRow> Repository::questRows() const {
    vector<QuestRow> rows;
    for (const auto &pair : state_->quests) {
        const Quest &item = pair.second;
        QuestRow row;
        row.id = item.questId;
        row.title = item.title;
        row.status = item.status;
        row.difficulty = item.difficulty;
        row.reward = item.reward;
        row.required = item.required;
        row.progress = item.progress;
        row.pct = questPct(item);
        row.team = item.team;
        row.rank = statusRank(item.status);
        rows.push_back(row);
    }
    return rows;
}
