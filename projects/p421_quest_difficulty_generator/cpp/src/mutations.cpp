#include "app.hpp"

static std::string create_message(const std::string &action, const Quest &quest) {
    int score = calculate_score(quest.tier, quest.enemy, quest.skill, quest.time);
    return "OK " + action + " " + quest.qid + " " + std::to_string(score) + " " + grade_for(score);
}

bool add_quest(Store &store, History &history, const std::vector<std::string> &args,
               std::string &message, std::string &error) {
    const std::string &qid = args[0];
    if (!valid_id(qid)) {
        error = "ARG";
        return false;
    }
    int tier = 0;
    if (!parse_range(args[1], 1, 5, tier, error)) {
        return false;
    }
    int enemy = 0;
    if (!parse_range(args[2], 1, 1000, enemy, error)) {
        return false;
    }
    int skill = 0;
    if (!parse_range(args[3], 1, 1000, skill, error)) {
        return false;
    }
    int time = 0;
    if (!parse_range(args[4], 1, 300, time, error)) {
        return false;
    }
    if (store.has(qid)) {
        error = "DUPLICATE";
        return false;
    }
    if (store.count() >= store.capacity) {
        error = "CAPACITY";
        return false;
    }
    Quest quest(qid, tier, enemy, skill, time);
    history.record("ADD", NULL, qid);
    store.put(quest);
    message = create_message("ADD", quest);
    error.clear();
    return true;
}

bool update_quest(Store &store, History &history, const std::vector<std::string> &args,
                  std::string &message, std::string &error) {
    const std::string &qid = args[0];
    if (!valid_id(qid)) {
        error = "ARG";
        return false;
    }
    std::string field;
    if (!parse_field(args[1], field)) {
        error = "ARG";
        return false;
    }
    int low = 1;
    int high = 1;
    field_range(field, low, high);
    int value = 0;
    if (!parse_range(args[2], low, high, value, error)) {
        return false;
    }
    Quest *quest = store.get(qid);
    if (quest == NULL) {
        error = "NOT_FOUND";
        return false;
    }
    history.record("UPDATE", quest, qid);
    if (field == "tier") {
        quest->tier = value;
    } else if (field == "enemy") {
        quest->enemy = value;
    } else if (field == "skill") {
        quest->skill = value;
    } else {
        quest->time = value;
    }
    message = create_message("UPDATE", *quest);
    error.clear();
    return true;
}

bool delete_quest(Store &store, History &history, const std::vector<std::string> &args,
                  std::string &message, std::string &error) {
    const std::string &qid = args[0];
    if (!valid_id(qid)) {
        error = "ARG";
        return false;
    }
    Quest *quest = store.get(qid);
    if (quest == NULL) {
        error = "NOT_FOUND";
        return false;
    }
    history.record("DELETE", quest, qid);
    store.remove(qid);
    message = "OK DELETE " + qid;
    error.clear();
    return true;
}
