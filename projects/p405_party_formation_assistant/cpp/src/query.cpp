#include "app.hpp"

bool matchesClass(const Character &ch, const std::string &cls) {
    if (!validClass(cls)) {
        return false;
    }
    return ch.cls == cls;
}

std::vector<Character> byClass(const std::vector<Character> &roster, const std::string &cls) {
    std::vector<Character> matches;
    for (std::size_t i = 0; i < roster.size(); i += 1) {
        if (matchesClass(roster[i], cls)) {
            matches.push_back(roster[i]);
        }
    }
    std::sort(matches.begin(), matches.end(), [](const Character &a, const Character &b) {
        if (a.power != b.power) {
            return a.power > b.power;
        }
        return a.id < b.id;
    });
    return matches;
}

std::vector<int> partyIds(const Store &store) {
    std::vector<int> ids = store.partySorted();
    std::vector<int> result;
    for (std::size_t i = 0; i < ids.size(); i += 1) {
        for (std::size_t j = 0; j < store.roster.size(); j += 1) {
            if (store.roster[j].id == ids[i]) {
                result.push_back(ids[i]);
                break;
            }
        }
    }
    return result;
}

QueryKind queryKind(const std::vector<std::string> &tokens) {
    QueryKind kind;
    kind.ok = false;
    if (tokens.size() == 3 && tokens[1] == "CLASS" && validClass(tokens[2])) {
        kind.ok = true;
        kind.mode = "class";
        kind.cls = tokens[2];
        return kind;
    }
    if (tokens.size() == 2 && tokens[1] == "PARTY") {
        kind.ok = true;
        kind.mode = "party";
        kind.cls = "";
    }
    return kind;
}
