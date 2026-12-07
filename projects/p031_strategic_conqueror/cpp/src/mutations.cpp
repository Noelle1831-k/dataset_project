#include "app.hpp"

string do_init(World &world, History &hist, const vector<string> &args) {
    if (args.size() == 0) {
        hist.push("RESET", world.snapshot());
        world.reset();
        return "OK RESET";
    }
    if (args.size() != 5) {
        return "ERR ARGS";
    }
    ParseInt troops = parse_nonneg(args[3]);
    ParseInt gold = parse_nonneg(args[4]);
    if (!troops.ok || !gold.ok) {
        return "ERR RANGE";
    }
    if (!is_terrain(args[2])) {
        return "ERR TERRAIN";
    }
    if (world.get(args[0]) != NULL) {
        return "ERR DUP_ID";
    }
    if (world.count() >= MAX_TERRITORIES) {
        return "ERR CAPACITY";
    }
    hist.push("INIT", world.snapshot());
    world.turn += 1;
    Territory rec = make_record(args[1], args[2], troops.value, gold.value, world.turn);
    rec.id = args[0];
    world.put(args[0], rec);
    return "OK INIT " + args[0];
}

string do_recruit(World &world, History &hist, const vector<string> &args) {
    if (args.size() != 2) {
        return "ERR ARGS";
    }
    ParseInt count = parse_nonneg(args[1]);
    if (!count.ok || count.value <= 0) {
        return "ERR RANGE";
    }
    Territory *rec = world.get(args[0]);
    if (rec == NULL) {
        return "ERR NO_ID";
    }
    int cost = count.value * 2;
    if (rec->gold < cost) {
        return "ERR GOLD";
    }
    hist.push("RECRUIT", world.snapshot());
    world.turn += 1;
    rec->gold -= cost;
    rec->troops += count.value;
    recompute_power(*rec);
    rec->turn = world.turn;
    return "OK RECRUIT " + args[0] + " " + to_string(rec->troops);
}

string do_move(World &world, History &hist, const vector<string> &args) {
    if (args.size() != 3) {
        return "ERR ARGS";
    }
    ParseInt count = parse_nonneg(args[2]);
    if (!count.ok || count.value <= 0) {
        return "ERR RANGE";
    }
    if (args[0] == args[1]) {
        return "ERR SAME";
    }
    Territory *src = world.get(args[0]);
    Territory *dst = world.get(args[1]);
    if (src == NULL || dst == NULL) {
        return "ERR NO_ID";
    }
    if (src->owner != dst->owner) {
        return "ERR OWNER";
    }
    if (src->troops < count.value) {
        return "ERR TROOPS";
    }
    int cost = count.value * terrain_cost(dst->terrain);
    if (src->gold < cost) {
        return "ERR GOLD";
    }
    hist.push("MOVE", world.snapshot());
    world.turn += 1;
    src->troops -= count.value;
    src->gold -= cost;
    dst->troops += count.value;
    recompute_power(*src);
    recompute_power(*dst);
    src->turn = world.turn;
    dst->turn = world.turn;
    return "OK MOVE " + args[0] + " " + args[1] + " " + to_string(src->troops);
}

string do_attack(World &world, History &hist, const vector<string> &args) {
    if (args.size() != 4) {
        return "ERR ARGS";
    }
    ParseInt count = parse_nonneg(args[2]);
    if (!count.ok || count.value <= 0) {
        return "ERR RANGE";
    }
    if (!is_unit(args[3])) {
        return "ERR UNIT";
    }
    Territory *src = world.get(args[0]);
    Territory *dst = world.get(args[1]);
    if (src == NULL || dst == NULL) {
        return "ERR NO_ID";
    }
    if (args[0] == args[1] || src->owner == dst->owner) {
        return "ERR OWNER";
    }
    if (src->troops < count.value) {
        return "ERR TROOPS";
    }
    int attack_eff = (count.value * unit_mul(args[3])) / 100;
    int defend_eff = (dst->troops * terrain_mul(dst->terrain)) / 100;
    if (attack_eff <= 0) {
        attack_eff = 1;
    }
    hist.push("ATTACK", world.snapshot());
    world.turn += 1;
    string result = "LOSS";
    if (attack_eff > defend_eff) {
        result = "WIN";
        int plunder = dst->gold / 2;
        dst->gold -= plunder;
        dst->owner = src->owner;
        dst->troops = attack_eff - defend_eff;
        src->troops -= count.value;
        src->gold += plunder;
    } else {
        int losses = attack_eff / 2;
        if (losses > dst->troops) {
            losses = dst->troops;
        }
        dst->troops -= losses;
        src->troops -= count.value;
    }
    recompute_power(*src);
    recompute_power(*dst);
    src->turn = world.turn;
    dst->turn = world.turn;
    return "OK ATTACK " + result + " " + args[1] + " " + to_string(dst->troops);
}
