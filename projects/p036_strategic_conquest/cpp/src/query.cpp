#include "app.hpp"

std::string owner_label(const Game &game, int owner) {
    if (owner == NEUTRAL || owner < 0 || owner >= static_cast<int>(game.empires.size())) {
        return "neutral";
    }
    return game.empires[owner].name;
}

Census census(const Game &game) {
    Census result;
    result.owned = 0;
    result.neutral = 0;
    result.water = 0;
    for (std::size_t i = 0; i < game.territories.size(); ++i) {
        const Territory &terr = game.territories[i];
        if (terr.terrain == 4) {
            result.water += 1;
        } else if (terr.owner == NEUTRAL) {
            result.neutral += 1;
        } else {
            result.owned += 1;
        }
    }
    return result;
}

static std::vector<std::string> query_empire(const Game &game, const std::string &name) {
    if (!valid_empire_name(name)) {
        return {"ERR ARG"};
    }
    int idx = game.find_empire(name);
    if (idx < 0) {
        return {"ERR EMPIRE"};
    }
    const Empire &emp = game.empires[idx];
    int count = game.owned_count(idx);
    int troops = game.owned_troops(idx);
    std::vector<std::string> lines;
    lines.push_back("EMPIRE " + emp.name + " gold=" + std::to_string(emp.gold) +
                    " terr=" + std::to_string(count) + " troops=" + std::to_string(troops));
    for (std::size_t i = 0; i < game.territories.size(); ++i) {
        const Territory &terr = game.territories[i];
        if (terr.owner != idx) {
            continue;
        }
        lines.push_back("T " + std::to_string(terr.tid) + " " + terrain_name(terr.terrain) +
                        " " + std::to_string(terr.troops) + " " + std::to_string(terr.income));
    }
    return lines;
}

static std::vector<std::string> query_terr(const Game &game, const std::string &text) {
    int tid = 0;
    if (!parse_int(text, tid)) {
        return {"ERR ARG"};
    }
    if (tid < 1 || tid > game.count) {
        return {"ERR TERR"};
    }
    const Territory &terr = game.territories[tid - 1];
    return {"TERR " + std::to_string(terr.tid) + " " + terrain_name(terr.terrain) + " " +
            owner_label(game, terr.owner) + " " + std::to_string(terr.troops) + " " +
            std::to_string(terr.income) + " " + std::to_string(terr.defense) + " adj=" +
            std::to_string(terr.neighbors.size())};
}

static std::vector<std::string> query_map(const Game &game) {
    Census info = census(game);
    std::vector<std::string> lines;
    lines.push_back("MAP terr=" + std::to_string(game.count) + " owned=" +
                    std::to_string(info.owned) + " neutral=" + std::to_string(info.neutral) +
                    " water=" + std::to_string(info.water));
    for (std::size_t i = 0; i < game.territories.size(); ++i) {
        const Territory &terr = game.territories[i];
        lines.push_back("T " + std::to_string(terr.tid) + " " + terrain_name(terr.terrain) +
                        " " + owner_label(game, terr.owner) + " " +
                        std::to_string(terr.troops));
    }
    return lines;
}

std::vector<std::string> query_command(Game &game, const std::vector<std::string> &args) {
    if (args.empty()) {
        return {"ERR SYNTAX"};
    }
    if (!game.ready) {
        return {"ERR INIT"};
    }
    std::string sub = args[0];
    for (std::size_t i = 0; i < sub.size(); ++i) {
        sub[i] = static_cast<char>(std::toupper(static_cast<unsigned char>(sub[i])));
    }
    if (sub == "EMPIRE") {
        if (args.size() != 2) {
            return {"ERR SYNTAX"};
        }
        return query_empire(game, args[1]);
    }
    if (sub == "TERR") {
        if (args.size() != 2) {
            return {"ERR SYNTAX"};
        }
        return query_terr(game, args[1]);
    }
    if (sub == "MAP") {
        if (args.size() != 1) {
            return {"ERR SYNTAX"};
        }
        return query_map(game);
    }
    return {"ERR ARG"};
}
