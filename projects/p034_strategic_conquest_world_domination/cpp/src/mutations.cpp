#include "app.hpp"

bool battle(Game &game, Region &source, Region &target, int sent, std::string &previousOwner) {
    int attack = sent * 100 + source.income * 2 + (game.turn % 3) * 4;
    int defend = target.troops * 100 + target.defense * 13 + terrain_bonus(target.terrain) * 9 +
        (game.turn % 2) * 3;
    if (attack > defend) {
        int survivors = sent - target.troops / 2;
        if (survivors < 1) {
            survivors = 1;
        }
        previousOwner = target.owner;
        target.owner = source.owner;
        target.troops = survivors;
        source.troops -= sent;
        return true;
    }
    target.troops = std::max(1, target.troops - sent / 4);
    source.troops -= sent;
    previousOwner = target.owner;
    return false;
}

std::string march_text(const std::string &prefix, const MarchResult &payload) {
    return prefix + " from=" + std::to_string(payload.from) + " to=" + std::to_string(payload.to) +
        " result=" + payload.result + " owner=" + payload.owner + " troops=" + std::to_string(payload.troops) +
        " attacker=" + std::to_string(payload.attacker) + " turn=" + std::to_string(payload.turn);
}

static MarchResult make_payload(int fromId, int toId, const std::string &result, const Region &target,
                                const Region &source, int turn, const std::string &previous) {
    return {fromId, toId, result, target.owner, target.troops, source.troops, turn, previous};
}

std::string do_march(Game &game, int sourceId, int targetId, int sent, MarchResult &out) {
    Region *source = find_region(game, sourceId);
    if (source == nullptr) {
        return "ERR UNKNOWN_TERRITORY";
    }
    Region *target = find_region(game, targetId);
    if (target == nullptr) {
        return "ERR UNKNOWN_TERRITORY";
    }
    if (source->owner != "P1") {
        return "ERR NOT_OWNER";
    }
    if (sourceId == targetId) {
        return "ERR SAME_TERRITORY";
    }
    if (std::find(source->neighbors.begin(), source->neighbors.end(), targetId) == source->neighbors.end()) {
        return "ERR NOT_ADJACENT";
    }
    if (sent <= 0) {
        return "ERR RANGE";
    }
    if (sent >= source->troops) {
        return "ERR NOT_ENOUGH_TROOPS";
    }
    std::string previous = target->owner;
    std::string result = "MOVE";
    if (target->owner == source->owner) {
        target->troops += sent;
        source->troops -= sent;
    } else {
        bool captured = battle(game, *source, *target, sent, previous);
        result = captured ? "CAPTURE" : "REPELLED";
    }
    recount(game);
    out = make_payload(sourceId, targetId, result, *target, *source, game.turn, previous);
    return "";
}

std::string do_recruit(Game &game, int territoryId, int amount, int &newTroops, int &gold) {
    Region *region = find_region(game, territoryId);
    if (region == nullptr) {
        return "ERR UNKNOWN_TERRITORY";
    }
    if (region->owner != "P1") {
        return "ERR NOT_OWNER";
    }
    if (amount <= 0 || amount > 50) {
        return "ERR RANGE";
    }
    Faction *faction = get_faction(game, "P1");
    int cost = amount * 3;
    if (faction->gold < cost) {
        return "ERR NOT_ENOUGH_GOLD";
    }
    faction->gold -= cost;
    region->troops += amount;
    recount(game);
    newTroops = region->troops;
    gold = faction->gold;
    return "";
}

std::string do_fortify(Game &game, int territoryId, int points, int &newDefense, int &gold) {
    Region *region = find_region(game, territoryId);
    if (region == nullptr) {
        return "ERR UNKNOWN_TERRITORY";
    }
    if (region->owner != "P1") {
        return "ERR NOT_OWNER";
    }
    if (points <= 0 || points > 10) {
        return "ERR RANGE";
    }
    if (region->defense >= 60) {
        return "ERR DEFENSE_CAP";
    }
    Faction *faction = get_faction(game, "P1");
    int cost = points * 5;
    if (faction->gold < cost) {
        return "ERR NOT_ENOUGH_GOLD";
    }
    faction->gold -= cost;
    region->defense = std::min(60, region->defense + points);
    newDefense = region->defense;
    gold = faction->gold;
    return "";
}

AiChoice choose_ai_move(Game &game, const std::string &owner) {
    AiChoice best{false, 0, 0, 0};
    for (const Region &source : game.regions) {
        if (source.owner != owner || source.troops < 6) {
            continue;
        }
        for (int targetId : source.neighbors) {
            Region *target = find_region(game, targetId);
            if (target == nullptr || target->owner == owner) {
                continue;
            }
            int priority = target->defense * 5 + target->troops * 2 - terrain_bonus(target->terrain) * 3;
            bool better = !best.found || priority < best.priority;
            if (!better && best.found && priority == best.priority) {
                better = targetId < best.targetId || (targetId == best.targetId && source.id < best.sourceId);
            }
            if (better) {
                best = {true, priority, source.id, targetId};
            }
        }
    }
    return best;
}

std::vector<std::string> ai_phase(Game &game) {
    std::vector<std::string> lines;
    const std::string owners[2] = {"A1", "A2"};
    for (const std::string &owner : owners) {
        AiChoice choice = choose_ai_move(game, owner);
        if (!choice.found) {
            continue;
        }
        Region *source = find_region(game, choice.sourceId);
        Region *target = find_region(game, choice.targetId);
        int sent = source->troops * 3 / 5;
        if (sent < 2) {
            sent = 2;
        }
        if (sent >= source->troops) {
            sent = source->troops - 1;
        }
        std::string previous = target->owner;
        bool captured = battle(game, *source, *target, sent, previous);
        recount(game);
        MarchResult payload = make_payload(source->id, target->id, captured ? "CAPTURE" : "REPELLED",
                                           *target, *source, game.turn, previous);
        lines.push_back(march_text("AI MARCH", payload));
    }
    return lines;
}

std::string do_step(Game &game, int &gained, std::vector<std::string> &aiLines) {
    if (game.turn >= game.maxTurns) {
        return "ERR MAX_TURNS";
    }
    game.turn += 1;
    gained = get_faction(game, "P1")->income;
    for (Faction &faction : game.factions) {
        faction.gold += faction.income;
    }
    recount(game);
    aiLines = ai_phase(game);
    return "";
}
