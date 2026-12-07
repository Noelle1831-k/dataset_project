#include "common.hpp"

using namespace std;
using namespace engine;

Engine::Engine() : repo(&state) {
    journal.reset(state);
}

void Engine::commit(const string &command, const string &note) {
    journal.record(state, command, note);
}

OpResult Engine::initParty(const string &party, int capacity) {
    OpResult out;
    if (state.initialized) {
        out.code = "DUP_INIT";
        return out;
    }
    state.initialized = true;
    state.party = party;
    state.capacity = capacity;
    state.tick = 0;
    commit("INIT", "party=" + party + " capacity=" + to_string(capacity));
    out.ok = true;
    out.lines.push_back("OK INIT party=" + party + " capacity=" + to_string(capacity));
    return out;
}

OpResult Engine::registerMember(const string &memberId, const string &name,
                                const string &role) {
    OpResult out;
    if (!state.initialized) {
        out.code = "NOT_INIT";
        return out;
    }
    if (repo.member(memberId) != nullptr) {
        out.code = "DUP_ID";
        return out;
    }
    if (static_cast<int>(state.members.size()) >= state.capacity) {
        out.code = "CAPACITY";
        return out;
    }
    const Member item = buildMember(memberId, name, role, state.nextSlot);
    repo.addMember(item);
    commit("REGISTER", "member=" + memberId + " role=" + role);
    out.ok = true;
    out.lines.push_back("OK REGISTER member=" + memberId + " name=" + name +
                        " role=" + role + " slot=" + to_string(item.slot));
    return out;
}

OpResult Engine::createQuest(const string &questId, const string &title,
                             int difficulty, i64 reward) {
    OpResult out;
    if (!state.initialized) {
        out.code = "NOT_INIT";
        return out;
    }
    if (repo.quest(questId) != nullptr) {
        out.code = "DUP_ID";
        return out;
    }
    const Quest item = buildQuest(questId, title, difficulty, reward);
    repo.addQuest(item);
    commit("QUEST", "quest=" + questId + " difficulty=" + to_string(difficulty));
    out.ok = true;
    out.lines.push_back("OK QUEST quest=" + questId + " difficulty=" +
                        to_string(difficulty) + " required=" +
                        to_string(item.required) + " reward=" + to_string(reward));
    return out;
}

OpResult Engine::assignMember(const string &questId, const string &memberId) {
    OpResult out;
    if (!state.initialized) {
        out.code = "NOT_INIT";
        return out;
    }
    Quest *item = repo.quest(questId);
    if (item == nullptr || repo.member(memberId) == nullptr) {
        out.code = "NOT_FOUND";
        return out;
    }
    if (item->status == "done") {
        out.code = "QUEST_STATE";
        return out;
    }
    if (find(item->team.begin(), item->team.end(), memberId) != item->team.end()) {
        out.code = "DUP_ASSIGN";
        return out;
    }
    if (item->team.size() >= 3) {
        out.code = "TEAM_FULL";
        return out;
    }
    item->team.push_back(memberId);
    item->status = "active";
    commit("ASSIGN", "quest=" + questId + " member=" + memberId);
    out.ok = true;
    out.lines.push_back("OK ASSIGN quest=" + questId + " member=" + memberId +
                        " team=" + to_string(item->team.size()) +
                        " state=" + item->status);
    return out;
}

OpResult Engine::advanceQuest(const string &questId, i64 points) {
    OpResult out;
    Quest *item = repo.quest(questId);
    if (item == nullptr) {
        out.code = "NOT_FOUND";
        return out;
    }
    if (item->status != "active") {
        out.code = "QUEST_STATE";
        return out;
    }
    set<string> roles;
    for (const string &memberId : item->team) {
        roles.insert(repo.member(memberId)->role);
    }
    const i64 effective = points + static_cast<i64>(item->team.size()) * 3 +
                          static_cast<i64>(roles.size()) * 2;
    const i64 before = questPct(*item);
    item->progress = min(item->required, item->progress + effective);
    const i64 after = questPct(*item);
    if (item->progress >= item->required) {
        item->status = "done";
        for (const string &memberId : item->team) {
            Member *member = repo.member(memberId);
            member->points += item->reward;
            member->completed += 1;
        }
    }
    state.tick += 1;
    out.ok = true;
    out.lines.push_back("OK ADVANCE quest=" + questId + " applied=" +
                        to_string(effective) + " progress=" +
                        to_string(item->progress) + "/" + to_string(item->required) +
                        " state=" + item->status + " tick=" + to_string(state.tick));
    for (int threshold : {25, 50, 75, 100}) {
        if (before < threshold && threshold <= after) {
            out.lines.push_back("ALERT quest=" + questId + " threshold=" +
                                to_string(threshold));
        }
    }
    commit("ADVANCE", "quest=" + questId + " applied=" + to_string(effective) +
           " state=" + item->status);
    return out;
}

OpResult Engine::rollback(int steps) {
    OpResult out;
    RollbackResult restored = journal.rollback(steps);
    if (!restored.ok) {
        out.code = restored.error;
        return out;
    }
    state = restored.state;
    repo.bind(&state);
    out.ok = true;
    out.lines.push_back("OK ROLLBACK steps=" + to_string(steps) +
                        " tick=" + to_string(restored.tick));
    return out;
}
