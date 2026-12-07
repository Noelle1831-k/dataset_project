#include "app.hpp"

#include <iostream>

void cmdAdd(Store &store, const std::vector<std::string> &args) {
    if (args.size() != 4) {
        std::cout << "ERR BAD_ARGS\n";
        return;
    }
    const std::string &qid = args[0];
    if (!validId(qid)) {
        std::cout << "ERR BAD_ID\n";
        return;
    }
    std::vector<std::string> tail(args.begin() + 1, args.end());
    QuestParams params;
    if (!parseQuestParams(tail, params)) {
        std::cout << "ERR BAD_ARGS\n";
        return;
    }
    if (!paramsInRange(params)) {
        std::cout << "ERR RANGE\n";
        return;
    }
    if (store.find(qid) != nullptr) {
        std::cout << "ERR ID_EXISTS\n";
        return;
    }
    Quest quest(qid, params.enemy, params.skills, params.limit);
    store.add(quest);
    recordAdd(qid);
    std::cout << "OK ADD " << qid << "\n";
}

void cmdUpdate(Store &store, const std::vector<std::string> &args) {
    if (args.size() != 4) {
        std::cout << "ERR BAD_ARGS\n";
        return;
    }
    const std::string &qid = args[0];
    Quest *quest = store.findActive(qid);
    if (quest == nullptr) {
        std::cout << "ERR NO_ENTRY\n";
        return;
    }
    std::vector<std::string> tail(args.begin() + 1, args.end());
    QuestParams params;
    if (!parseQuestParams(tail, params)) {
        std::cout << "ERR BAD_ARGS\n";
        return;
    }
    if (!paramsInRange(params)) {
        std::cout << "ERR RANGE\n";
        return;
    }
    Snapshot previous = quest->snapshot();
    quest->enemy = params.enemy;
    quest->skills = params.skills;
    quest->timeLimit = params.limit;
    quest->revision += 1;
    recordUpdate(qid, previous);
    std::cout << "OK UPDATE " << qid << " " << quest->revision << "\n";
}

void cmdDelete(Store &store, const std::vector<std::string> &args) {
    if (args.size() != 1) {
        std::cout << "ERR BAD_ARGS\n";
        return;
    }
    const std::string &qid = args[0];
    Quest *quest = store.findActive(qid);
    if (quest == nullptr) {
        std::cout << "ERR NO_ENTRY\n";
        return;
    }
    store.markDeleted(qid, true);
    recordDelete(qid);
    std::cout << "OK DELETE " << qid << "\n";
}
