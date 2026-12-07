#include "common.hpp"

namespace engine {
namespace {

std::string error_line(const char* code) {
    return std::string("ERR ") + code;
}

std::string kingdom_line(const Kingdom& kingdom, const std::string& action) {
    return action + " id=" + kingdom.kid + " troops=" + std::to_string(kingdom.troops) +
           " grain=" + std::to_string(kingdom.grain) +
           " gold=" + std::to_string(kingdom.gold);
}

}  // namespace

OperationEngine::OperationEngine(Registry& registry, Journal& journal)
    : registry_(registry), journal_(journal) {}

std::string OperationEngine::found(const Args& args) {
    const std::vector<std::string> required = {"id", "name", "terrain", "grain", "gold",
                                               "troops"};
    if (!has_all(args, required)) {
        return error_line("SYNTAX");
    }
    const auto grain = nonnegative_arg(args, "grain");
    const auto gold = nonnegative_arg(args, "gold");
    const auto troops = positive_arg(args, "troops");
    if (!grain.has_value() || !gold.has_value() || !troops.has_value()) {
        return error_line("SYNTAX");
    }
    const std::string terrain = args.get_or("terrain", "");
    if (!terrain_bonus(terrain).has_value()) {
        return error_line("TERRAIN");
    }
    const std::string kid = args.get_or("id", "");
    const std::string name = args.get_or("name", "");
    if (!valid_word(kid)) {
        return error_line("ID");
    }
    if (!valid_word(name)) {
        return error_line("NAME");
    }
    if (registry_.has(kid)) {
        return error_line("EXISTS");
    }
    const auto kingdom = make_kingdom(kid, name, terrain, *grain, *gold, *troops);
    if (!kingdom.has_value()) {
        return error_line("SYNTAX");
    }
    journal_.record("FOUND", registry_.snapshot());
    registry_.add(*kingdom);
    return "FOUND id=" + kingdom->kid + " terrain=" + kingdom->terrain +
           " status=" + kingdom->status;
}

std::string OperationEngine::develop(const Args& args) {
    const std::vector<std::string> required = {"id", "sector", "amount"};
    if (!has_all(args, required)) {
        return error_line("SYNTAX");
    }
    Kingdom* kingdom = nullptr;
    if (registry_.locate(args.get_or("id", ""), kingdom) != Status::Ok) {
        return error_line("NOTFOUND");
    }
    const std::string sector = args.get_or("sector", "");
    if (!is_sector(sector)) {
        return error_line("SECTOR");
    }
    const auto amount = positive_arg(args, "amount", 10);
    if (!amount.has_value()) {
        return error_line("SYNTAX");
    }
    if (kingdom->status != kActive) {
        return error_line("STATE");
    }
    const i64 gold_cost = *amount * 25;
    const i64 grain_cost = *amount * 10;
    if (kingdom->gold < gold_cost || kingdom->grain < grain_cost) {
        return error_line("RESOURCE");
    }
    journal_.record("DEVELOP", registry_.snapshot());
    kingdom->gold -= gold_cost;
    kingdom->grain -= grain_cost;
    i64* level = sector == "farm"       ? &kingdom->farm
                 : sector == "mine"     ? &kingdom->mine
                 : sector == "barracks" ? &kingdom->barracks
                                        : &kingdom->walls;
    *level += *amount;
    return "DEVELOP id=" + kingdom->kid + " sector=" + sector +
           " level=" + std::to_string(*level) + " grain=" + std::to_string(kingdom->grain) +
           " gold=" + std::to_string(kingdom->gold);
}

std::string OperationEngine::recruit(const Args& args) {
    const std::vector<std::string> required = {"id", "amount"};
    if (!has_all(args, required)) {
        return error_line("SYNTAX");
    }
    Kingdom* kingdom = nullptr;
    if (registry_.locate(args.get_or("id", ""), kingdom) != Status::Ok) {
        return error_line("NOTFOUND");
    }
    const auto amount = positive_arg(args, "amount", 50);
    if (!amount.has_value()) {
        return error_line("SYNTAX");
    }
    if (kingdom->status != kActive) {
        return error_line("STATE");
    }
    const i64 gold_cost = *amount * 12;
    const i64 grain_cost = *amount * 6;
    if (kingdom->gold < gold_cost || kingdom->grain < grain_cost) {
        return error_line("RESOURCE");
    }
    journal_.record("RECRUIT", registry_.snapshot());
    kingdom->gold -= gold_cost;
    kingdom->grain -= grain_cost;
    kingdom->troops += *amount;
    return kingdom_line(*kingdom, "RECRUIT");
}

std::string OperationEngine::march(const Args& args) {
    const std::vector<std::string> required = {"attacker", "defender", "troops"};
    if (!has_all(args, required)) {
        return error_line("SYNTAX");
    }
    const auto sent = positive_arg(args, "troops");
    if (!sent.has_value()) {
        return error_line("SYNTAX");
    }
    Kingdom* attacker = nullptr;
    Kingdom* defender = nullptr;
    if (registry_.locate(args.get_or("attacker", ""), attacker) != Status::Ok ||
        registry_.locate(args.get_or("defender", ""), defender) != Status::Ok) {
        return error_line("NOTFOUND");
    }
    if (attacker->kid == defender->kid) {
        return error_line("BAD_TARGET");
    }
    if (attacker->status != kActive || defender->status != kActive) {
        return error_line("STATE");
    }
    if (*sent > attacker->troops) {
        return error_line("TROOPS");
    }
    journal_.record("MARCH", registry_.snapshot());
    const auto attacker_bonus = terrain_bonus(attacker->terrain).value_or(TerrainBonus{});
    const auto defender_bonus = terrain_bonus(defender->terrain).value_or(TerrainBonus{});
    const i64 attack_power =
        *sent * (attacker->morale + attacker->barracks * 6 + attacker_bonus.attack * 10);
    const i64 defense_power =
        defender->troops *
        (defender->morale + defender->walls * 8 + defender_bonus.defense * 10);
    i64 attacker_losses = 0;
    i64 defender_losses = 0;
    i64 loot = 0;
    const std::string result = attack_power > defense_power ? "WIN" : "LOSS";
    if (result == "WIN") {
        defender_losses = std::min(defender->troops, *sent / 2 + 8);
        attacker_losses = std::min(*sent, defender->troops / 4 + 3);
        loot = std::min(defender->gold, defender_losses * 4 + 5);
        defender->gold -= loot;
        attacker->gold += loot;
        ++attacker->wins;
        ++defender->losses;
        attacker->morale = std::min<i64>(100, attacker->morale + 4);
        defender->morale = std::max<i64>(0, defender->morale - 6);
    } else {
        attacker_losses = std::min(*sent, defender->troops / 3 + 6);
        defender_losses = std::min(defender->troops, *sent / 4 + 2);
        ++attacker->losses;
        ++defender->wins;
        attacker->morale = std::max<i64>(0, attacker->morale - 8);
        defender->morale = std::min<i64>(100, defender->morale + 3);
    }
    attacker->troops -= attacker_losses;
    defender->troops -= defender_losses;
    if (attacker->troops == 0) {
        attacker->status = kFallen;
    }
    if (defender->troops == 0) {
        defender->status = kFallen;
    }
    return "BATTLE attacker=" + attacker->kid + " defender=" + defender->kid +
           " result=" + result + " attacker_losses=" + std::to_string(attacker_losses) +
           " defender_losses=" + std::to_string(defender_losses) +
           " loot=" + std::to_string(loot) +
           " attacker_troops=" + std::to_string(attacker->troops) +
           " defender_troops=" + std::to_string(defender->troops) +
           " attacker_status=" + attacker->status +
           " defender_status=" + defender->status;
}

}  // namespace engine
