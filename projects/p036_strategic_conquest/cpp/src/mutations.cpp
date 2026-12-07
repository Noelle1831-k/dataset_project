#include "app.hpp"

std::vector<std::string> init_command(Game &game, const std::vector<std::string> &args) {
    if (args.size() != 1) {
        return {"ERR SYNTAX"};
    }
    int count = 0;
    if (!parse_int(args[0], count)) {
        return {"ERR ARG"};
    }
    if (count < 1 || count > MAX_TERRITORIES) {
        return {"ERR RANGE"};
    }
    game.reset(count);
    history_clear(game);
    return {"OK INIT " + std::to_string(count)};
}

std::vector<std::string> claim_command(Game &game, const std::vector<std::string> &args) {
    if (args.size() != 3) {
        return {"ERR SYNTAX"};
    }
    const std::string &name = args[0];
    if (!valid_empire_name(name)) {
        return {"ERR ARG"};
    }
    int tid = 0;
    int troops = 0;
    if (!parse_int(args[1], tid) || !parse_int(args[2], troops)) {
        return {"ERR ARG"};
    }
    if (!game.ready) {
        return {"ERR INIT"};
    }
    if (tid < 1 || tid > game.count) {
        return {"ERR TERR"};
    }
    if (troops < 1 || troops > 99) {
        return {"ERR RANGE"};
    }
    Territory &terr = game.territories[tid - 1];
    if (terr.terrain == 4) {
        return {"ERR TERRAIN"};
    }
    if (terr.owner != NEUTRAL) {
        return {"ERR OWNED"};
    }
    int idx = game.find_empire(name);
    long long gold = idx >= 0 ? game.empires[idx].gold : 20;
    long long cost = troops + 2 * terr.defense;
    if (gold < cost) {
        return {"ERR GOLD"};
    }
    if (idx < 0) {
        if (static_cast<int>(game.empires.size()) >= MAX_EMPIRES) {
            return {"ERR RANGE"};
        }
        idx = game.create_empire(name);
    }
    history_push(game);
    game.empires[idx].gold -= cost;
    terr.owner = idx;
    terr.troops = troops;
    return {"OK CLAIM " + name + " T" + std::to_string(tid) + " cost=" +
            std::to_string(cost) + " gold=" + std::to_string(game.empires[idx].gold) +
            " troops=" + std::to_string(troops)};
}

std::vector<std::string> move_command(Game &game, const std::vector<std::string> &args) {
    if (args.size() != 4) {
        return {"ERR SYNTAX"};
    }
    const std::string &name = args[0];
    if (!valid_empire_name(name)) {
        return {"ERR ARG"};
    }
    int src_id = 0;
    int dst_id = 0;
    int troops = 0;
    if (!parse_int(args[1], src_id) || !parse_int(args[2], dst_id) ||
        !parse_int(args[3], troops)) {
        return {"ERR ARG"};
    }
    if (!game.ready) {
        return {"ERR INIT"};
    }
    int idx = game.find_empire(name);
    if (idx < 0) {
        return {"ERR EMPIRE"};
    }
    if (src_id < 1 || src_id > game.count || dst_id < 1 || dst_id > game.count) {
        return {"ERR TERR"};
    }
    Territory &src = game.territories[src_id - 1];
    Territory &dst = game.territories[dst_id - 1];
    if (src.owner != idx) {
        return {"ERR OWNER"};
    }
    if (troops < 1 || troops > src.troops) {
        return {"ERR TROOPS"};
    }
    if (src_id == dst_id || !adjacent(game, src_id, dst_id)) {
        return {"ERR ADJ"};
    }
    if (dst.terrain == 4) {
        return {"ERR TERRAIN"};
    }
    history_push(game);
    src.troops -= troops;
    if (dst.owner == NEUTRAL) {
        dst.owner = idx;
        dst.troops = troops;
        return {"OK MOVE " + name + " T" + std::to_string(src_id) + " T" +
                std::to_string(dst_id) + " kind=OCCUPY troops=" + std::to_string(troops)};
    }
    if (dst.owner == idx) {
        dst.troops = clamp_int(dst.troops + troops, 0, MAX_TROOPS);
        return {"OK MOVE " + name + " T" + std::to_string(src_id) + " T" +
                std::to_string(dst_id) + " kind=REINFORCE troops=" + std::to_string(troops)};
    }
    int defense = dst.troops + 2 * dst.defense;
    if (troops > defense) {
        int survivors = troops - defense;
        dst.owner = idx;
        dst.troops = clamp_int(survivors, 1, MAX_TROOPS);
        return {"OK COMBAT " + name + " T" + std::to_string(src_id) + " T" +
                std::to_string(dst_id) + " result=WIN survivors=" +
                std::to_string(dst.troops)};
    }
    dst.troops = std::max(1, dst.troops - troops / 2);
    return {"OK COMBAT " + name + " T" + std::to_string(src_id) + " T" +
            std::to_string(dst_id) + " result=LOSE defender=" + std::to_string(dst.troops)};
}

std::vector<std::string> tick_command(Game &game, const std::vector<std::string> &args) {
    if (args.size() != 1) {
        return {"ERR SYNTAX"};
    }
    int turns = 0;
    if (!parse_int(args[0], turns)) {
        return {"ERR ARG"};
    }
    if (!game.ready) {
        return {"ERR INIT"};
    }
    if (turns < 1 || turns > 500) {
        return {"ERR RANGE"};
    }
    for (int turn = 0; turn < turns; ++turn) {
        history_push(game);
        game.tick += 1;
        for (std::size_t e = 0; e < game.empires.size(); ++e) {
            int owner = static_cast<int>(e);
            int income = game.owned_income(owner);
            game.empires[e].gold += income;
            for (std::size_t t = 0; t < game.territories.size(); ++t) {
                Territory &terr = game.territories[t];
                if (terr.owner == owner) {
                    int growth = 1 + terr.income / 3;
                    terr.troops = clamp_int(terr.troops + growth, 0, MAX_TROOPS);
                }
            }
        }
    }
    return {"OK TICK turns=" + std::to_string(turns) + " tick=" + std::to_string(game.tick)};
}

std::vector<std::string> undo_command(Game &game, const std::vector<std::string> &args) {
    if (args.size() != 1) {
        return {"ERR SYNTAX"};
    }
    int steps = 0;
    if (!parse_int(args[0], steps)) {
        return {"ERR ARG"};
    }
    if (!game.ready) {
        return {"ERR INIT"};
    }
    if (steps < 1 || steps > 500) {
        return {"ERR RANGE"};
    }
    if (!history_undo(game, steps)) {
        return {"ERR UNDO"};
    }
    return {"OK UNDO steps=" + std::to_string(steps) + " tick=" + std::to_string(game.tick)};
}
