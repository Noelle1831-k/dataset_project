#include "app.hpp"

std::vector<std::string> cmd_init(Game &game, long long gold, long long cap)
{
    game.cur = new_state(gold, cap);
    game.undo.clear();
    std::vector<std::string> out;
    out.push_back("OK INIT " + std::to_string(gold) + " " + std::to_string(cap));
    return out;
}

std::vector<std::string> cmd_recruit(Game &game, const std::string &id,
                                     const std::string &type,
                                     const std::string &count_token)
{
    std::vector<std::string> out;
    if (!game.cur.inited) {
        out.push_back(err_line("NOT_INIT"));
        return out;
    }
    if (!valid_id(id)) {
        out.push_back(err_line("BAD_ID"));
        return out;
    }
    std::string code;
    if (!known_type(type, code)) {
        out.push_back(err_line("BAD_TYPE"));
        return out;
    }
    long long count = 0;
    if (!parse_non_negative(count_token, count)) {
        out.push_back(err_line("BAD_INT"));
        return out;
    }
    if (count <= 0 || count > 1000) {
        out.push_back(err_line("BAD_COUNT"));
        return out;
    }
    if (find_unit(game.cur, id) >= 0) {
        out.push_back(err_line("DUP_ID"));
        return out;
    }
    if (static_cast<int>(game.cur.units.size()) >= UNIT_CAP) {
        out.push_back(err_line("LIMIT"));
        return out;
    }
    long long cost = count * unit_cost(code);
    if (cost > game.cur.gold) {
        out.push_back(err_line("NO_GOLD"));
        return out;
    }
    long long need = count * unit_supply(code);
    if (supply_used(game.cur) + need > game.cur.cap) {
        out.push_back(err_line("NO_SUPPLY"));
        return out;
    }
    push_snapshot(game);
    game.cur.gold -= cost;
    Unit unit;
    unit.id = id;
    unit.type = code;
    unit.count = count;
    unit.terr = "HOME";
    game.cur.units.push_back(unit);
    out.push_back("OK RECRUIT " + id + " " + code + " " + std::to_string(count) + " " +
                  std::to_string(game.cur.gold));
    return out;
}

std::vector<std::string> cmd_deploy(Game &game, const std::string &id,
                                    const std::string &terr_name)
{
    std::vector<std::string> out;
    if (!game.cur.inited) {
        out.push_back(err_line("NOT_INIT"));
        return out;
    }
    if (!valid_id(id)) {
        out.push_back(err_line("BAD_ID"));
        return out;
    }
    int index = find_unit(game.cur, id);
    if (index < 0) {
        out.push_back(err_line("NO_UNIT"));
        return out;
    }
    Terr *terr = find_terr(game.cur, terr_name);
    if (terr == NULL) {
        out.push_back(err_line("NO_TERR"));
        return out;
    }
    if (!terr->owned) {
        out.push_back(err_line("NO_OWN"));
        return out;
    }
    Unit &unit = game.cur.units[index];
    if (unit.terr != terr_name) {
        push_snapshot(game);
        unit.terr = terr_name;
    }
    out.push_back("OK DEPLOY " + id + " " + terr_name + " " +
                  std::to_string(supply_used(game.cur)));
    return out;
}

std::vector<std::string> cmd_attack(Game &game, const std::string &id,
                                    const std::string &terr_name)
{
    std::vector<std::string> out;
    if (!game.cur.inited) {
        out.push_back(err_line("NOT_INIT"));
        return out;
    }
    if (!valid_id(id)) {
        out.push_back(err_line("BAD_ID"));
        return out;
    }
    int index = find_unit(game.cur, id);
    if (index < 0) {
        out.push_back(err_line("NO_UNIT"));
        return out;
    }
    Terr *terr = find_terr(game.cur, terr_name);
    if (terr == NULL) {
        out.push_back(err_line("NO_TERR"));
        return out;
    }
    if (terr->owned) {
        out.push_back(err_line("OWN_TERR"));
        return out;
    }
    Unit &unit = game.cur.units[index];
    long long atk = unit_attack(unit.type);
    long long power = unit.count * atk;
    long long defense = terr->defense;
    bool win = power > defense;
    push_snapshot(game);
    long long losses = 0;
    long long remaining = 0;
    std::string verdict;
    if (win) {
        losses = (defense + atk - 1) / atk;
        if (losses > unit.count) {
            losses = unit.count;
        }
        remaining = unit.count - losses;
        long long gain = defense / 2;
        terr->owned = true;
        terr->defense = 0;
        game.cur.gold += gain;
        verdict = "WIN";
    } else {
        losses = (defense - power) / atk + 1;
        if (losses > unit.count) {
            losses = unit.count;
        }
        remaining = unit.count - losses;
        terr->defense = defense - power / 2;
        verdict = "LOSE";
    }
    if (remaining > 0) {
        unit.count = remaining;
    } else {
        remove_unit(game.cur, index);
    }
    out.push_back("OK ATTACK " + id + " " + terr_name + " " + verdict + " " +
                  std::to_string(losses) + " " + std::to_string(remaining) + " " +
                  std::to_string(game.cur.gold));
    return out;
}

std::vector<std::string> cmd_disband(Game &game, const std::string &id)
{
    std::vector<std::string> out;
    if (!game.cur.inited) {
        out.push_back(err_line("NOT_INIT"));
        return out;
    }
    if (!valid_id(id)) {
        out.push_back(err_line("BAD_ID"));
        return out;
    }
    int index = find_unit(game.cur, id);
    if (index < 0) {
        out.push_back(err_line("NO_UNIT"));
        return out;
    }
    Unit &unit = game.cur.units[index];
    long long refund = unit.count * unit_cost(unit.type) / 4;
    std::string unit_id = unit.id;
    push_snapshot(game);
    game.cur.gold += refund;
    remove_unit(game.cur, index);
    out.push_back("OK DISBAND " + unit_id + " " + std::to_string(refund) + " " +
                  std::to_string(game.cur.gold));
    return out;
}
