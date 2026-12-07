#include "app.hpp"

std::vector<std::string> addCharacter(Store &store, History &history, const std::vector<std::string> &tokens) {
    AddArgs args;
    if (!parseAdd(tokens, args)) {
        return {"ERR ARGS"};
    }
    if (!validClass(args.cls)) {
        return {"ERR CLASS"};
    }
    if (store.find(args.id) >= 0) {
        return {"ERR DUP"};
    }
    history.push(store);
    Character ch;
    ch.id = args.id;
    ch.name = args.name;
    ch.cls = args.cls;
    ch.power = args.power;
    ch.synergy = args.synergy;
    store.roster.push_back(ch);
    return {"ADD OK " + std::to_string(args.id)};
}

std::vector<std::string> deleteCharacter(Store &store, History &history, const std::vector<std::string> &tokens) {
    if (tokens.size() != 2) {
        return {"ERR ARGS"};
    }
    long long id = 0;
    if (!parseInt(tokens[1], id) || !inRange(id, 1, 9999)) {
        return {"ERR ARGS"};
    }
    if (store.find(static_cast<int>(id)) < 0) {
        return {"ERR NOENT"};
    }
    history.push(store);
    store.remove(static_cast<int>(id));
    return {"DEL OK " + std::to_string(id)};
}

std::vector<std::string> updateCharacter(Store &store, History &history, const std::vector<std::string> &tokens) {
    SetArgs args;
    if (!parseSet(tokens, args)) {
        return {"ERR ARGS"};
    }
    Character *ch = store.get(args.id);
    if (ch == NULL) {
        return {"ERR NOENT"};
    }
    history.push(store);
    ch->power = args.power;
    ch->synergy = args.synergy;
    return {"SET OK " + std::to_string(args.id)};
}

std::vector<std::string> formParty(Store &store, History &history, const std::vector<std::string> &tokens) {
    if (tokens.size() != 2) {
        return {"ERR ARGS"};
    }
    long long maxsize = 0;
    if (!parseInt(tokens[1], maxsize) || !inRange(maxsize, 1, 8)) {
        return {"ERR RANGE"};
    }
    history.push(store);
    PartyResult result = buildParty(store.roster, static_cast<int>(maxsize));
    store.party = result.ids;
    std::string line = "FORM " + std::to_string(result.score) + " " + std::to_string(result.ids.size());
    for (std::size_t i = 0; i < result.ids.size(); i += 1) {
        line += " " + std::to_string(result.ids[i]);
    }
    return {line};
}

std::vector<std::string> evalParty(const Store &store) {
    ScoreParts parts = evaluateParty(store.roster, store.partySorted());
    std::string line = "EVAL " + std::to_string(parts.total) + " " + std::to_string(parts.base) +
                       " " + std::to_string(parts.pair) + " " + std::to_string(parts.bonus) +
                       " " + std::to_string(store.party.size());
    return {line};
}

std::vector<std::string> undoAction(Store &store, History &history, const std::vector<std::string> &tokens) {
    if (tokens.size() != 1) {
        return {"ERR ARGS"};
    }
    if (!history.undo(store)) {
        return {"UNDO EMPTY"};
    }
    return {"UNDO OK"};
}
