#include "app.hpp"

bool valid_fields(ll target, ll reward, ll priority) {
    return within(target, TARGET_MIN, TARGET_MAX)
        && within(reward, REWARD_MIN, REWARD_MAX)
        && within(priority, PRIORITY_MIN, PRIORITY_MAX);
}

std::string add_quest(State &state, int qid, int target, int reward, int priority) {
    if (qid <= 0) {
        return "ERR RANGE";
    }
    if (static_cast<int>(state.quests.size()) >= MAX_QUESTS) {
        return "ERR CAPACITY";
    }
    if (find_index(state, qid) >= 0) {
        return "ERR EXISTS";
    }
    if (!valid_fields(target, reward, priority)) {
        return "ERR RANGE";
    }
    history_record(state);
    state.quests.push_back(make_quest(qid, target, reward, priority));
    return "OK ADD " + std::to_string(qid);
}

std::string update_quest(State &state, int qid, int target, int reward, int priority) {
    if (!valid_fields(target, reward, priority)) {
        return "ERR RANGE";
    }
    Quest *quest = get_quest(state, qid);
    if (quest == nullptr) {
        return "ERR NOT_FOUND";
    }
    history_record(state);
    quest->target = target;
    quest->reward = reward;
    quest->priority = priority;
    clamp_progress(*quest);
    return "OK UPDATE " + std::to_string(qid);
}

std::string apply_act(State &state, int qid, int amount) {
    if (amount < 1 || amount > ACT_MAX) {
        return "ERR RANGE";
    }
    Quest *quest = get_quest(state, qid);
    if (quest == nullptr) {
        return "ERR NOT_FOUND";
    }
    if (quest->progress >= quest->target) {
        return "ERR DONE";
    }
    history_record(state);
    quest->progress += amount;
    clamp_progress(*quest);
    return "OK ACT " + std::to_string(qid) + " "
        + std::to_string(quest->progress) + " " + quest_status(*quest);
}

std::string remove_quest(State &state, int qid) {
    int index = find_index(state, qid);
    if (index < 0) {
        return "ERR NOT_FOUND";
    }
    history_record(state);
    state.quests.erase(state.quests.begin() + index);
    return "OK REMOVE " + std::to_string(qid);
}
