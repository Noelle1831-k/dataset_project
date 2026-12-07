#include "app.hpp"

namespace query {

std::vector<std::string> querySnipers(const State &state) {
    std::vector<std::string> out;
    for (std::size_t i = 0; i < state.snipers.size(); i += 1) {
        const Sniper &s = state.snipers[i];
        std::string line = "SNIPER " + s.id + " " + std::to_string(s.skill) + " " + s.rifle;
        line += " " + std::to_string(s.ammo) + " " + std::to_string(s.kills);
        line += " " + std::to_string(s.misses) + " " + std::to_string(s.score);
        line += " " + s.status;
        out.push_back(line);
    }
    if (out.empty()) {
        out.push_back("SNIPER EMPTY");
    }
    return out;
}

std::vector<std::string> queryTargets(const State &state) {
    std::vector<std::string> out;
    for (std::size_t i = 0; i < state.targets.size(); i += 1) {
        const Target &t = state.targets[i];
        std::string line = "TARGET " + t.id + " " + std::to_string(t.x) + " " + std::to_string(t.y);
        line += " " + std::to_string(t.value) + " " + std::to_string(t.armor) + " " + t.state;
        out.push_back(line);
    }
    if (out.empty()) {
        out.push_back("TARGET EMPTY");
    }
    return out;
}

std::vector<std::string> queryFind(State &state, const std::vector<std::string> &toks) {
    std::vector<std::string> out;
    if (toks.size() != 3) {
        out.push_back("ERR SYNTAX");
        return out;
    }
    int floor = 0;
    if (!parser::parseRange(toks[2], 0, 100, floor)) {
        out.push_back("ERR DOMAIN");
        return out;
    }
    std::vector<const Sniper *> matched;
    for (std::size_t i = 0; i < state.snipers.size(); i += 1) {
        if (state.snipers[i].skill >= floor) {
            matched.push_back(&state.snipers[i]);
        }
    }
    if (matched.empty()) {
        out.push_back("FIND EMPTY");
        return out;
    }
    std::sort(matched.begin(), matched.end(), [](const Sniper *a, const Sniper *b) {
        if (a->skill != b->skill) {
            return a->skill > b->skill;
        }
        return a->id < b->id;
    });
    for (std::size_t i = 0; i < matched.size(); i += 1) {
        const Sniper *rec = matched[i];
        out.push_back("FIND " + rec->id + " " + std::to_string(rec->skill) + " " + rec->rifle);
    }
    return out;
}

std::vector<std::string> queryState(const State &state) {
    std::vector<std::string> out;
    int active = store::countTargets(state, "ACTIVE");
    int eliminated = store::countTargets(state, "ELIMINATED");
    int escaped = store::countTargets(state, "ESCAPED");
    std::string head = "STATE mission " + state.mission;
    head += " difficulty " + std::to_string(state.difficulty);
    head += " tick " + std::to_string(state.tick);
    head += " limit " + std::to_string(state.tickLimit);
    head += " status " + state.status;
    head += " alert " + std::to_string(state.alert);
    out.push_back(head);
    std::string tail = "STATE snipers " + std::to_string(state.snipers.size());
    tail += " targets " + std::to_string(state.targets.size());
    tail += " active " + std::to_string(active);
    tail += " eliminated " + std::to_string(eliminated);
    tail += " escaped " + std::to_string(escaped);
    out.push_back(tail);
    return out;
}

std::vector<std::string> dispatch(State &state, const std::vector<std::string> &toks) {
    std::vector<std::string> out;
    if (toks.size() < 2) {
        out.push_back("ERR SYNTAX");
        return out;
    }
    std::string sub = toks[1];
    for (std::size_t i = 0; i < sub.size(); i += 1) {
        if (sub[i] >= 'a' && sub[i] <= 'z') {
            sub[i] = static_cast<char>(sub[i] - 32);
        }
    }
    if (sub == "SNIPERS") {
        if (toks.size() != 2) {
            out.push_back("ERR SYNTAX");
            return out;
        }
        return querySnipers(state);
    }
    if (sub == "TARGETS") {
        if (toks.size() != 2) {
            out.push_back("ERR SYNTAX");
            return out;
        }
        return queryTargets(state);
    }
    if (sub == "RANK") {
        return ranking::queryRank(state, toks);
    }
    if (sub == "FIND") {
        return queryFind(state, toks);
    }
    if (sub == "STATE") {
        if (toks.size() != 2) {
            out.push_back("ERR SYNTAX");
            return out;
        }
        return queryState(state);
    }
    if (sub == "STATS") {
        if (toks.size() != 2) {
            out.push_back("ERR SYNTAX");
            return out;
        }
        return analytics::queryStats(state);
    }
    out.push_back("ERR UNKNOWN");
    return out;
}

}
