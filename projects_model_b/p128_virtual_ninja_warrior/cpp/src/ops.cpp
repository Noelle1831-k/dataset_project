#include "common.hpp"

#include <algorithm>

using namespace std;

namespace engine {

namespace {

void require_args(const vector<string>& args, size_t expected) {
    if (args.size() != expected) {
        throw ProtocolError{"ARGS"};
    }
}

}  // namespace

vector<string> OperationEngine::register_ninja(const vector<string>& args) {
    require_args(args, 5);
    string ident = parse_ident(args[0], 16);
    string name = parse_ident(args[1], 24);
    i64 hp = parse_int(args[2], 1, 100);
    i64 stamina = parse_int(args[3], 0, 100);
    i64 stealth = parse_int(args[4], 0, 100);
    Ninja ninja = make_ninja(ident, name, hp, stamina, stealth);
    if (!registry.add(ninja)) {
        throw ProtocolError{"EXISTS"};
    }
    journal.record(MutationKind::ADD, ident);
    return {"OK REGISTER id=" + ident + " name=" + name +
            " hp=" + to_string(hp) + " stamina=" + to_string(stamina) +
            " stealth=" + to_string(stealth)};
}

vector<string> OperationEngine::update(const vector<string>& args) {
    require_args(args, 4);
    string ident = parse_ident(args[0], 16);
    i64 hp = parse_int(args[1], 0, 100);
    i64 stamina = parse_int(args[2], 0, 100);
    i64 stealth = parse_int(args[3], 0, 100);
    Ninja* ninja = registry.get(ident);
    if (ninja == nullptr) {
        throw ProtocolError{"NOT_FOUND"};
    }
    Ninja before = clone_ninja(*ninja);
    journal.record(MutationKind::SET, ident, &before);
    ninja->hp = hp;
    ninja->stamina = stamina;
    ninja->stealth = stealth;
    ninja->status = status_for(hp);
    return {"OK UPDATE id=" + ident + " hp=" + to_string(hp) +
            " stamina=" + to_string(stamina) + " stealth=" + to_string(stealth) +
            " status=" + status_text(ninja->status)};
}

vector<string> OperationEngine::remove(const vector<string>& args) {
    require_args(args, 1);
    string ident = parse_ident(args[0], 16);
    Ninja* ninja = registry.get(ident);
    if (ninja == nullptr) {
        throw ProtocolError{"NOT_FOUND"};
    }
    Ninja before = clone_ninja(*ninja);
    journal.record(MutationKind::DELETE, ident, &before);
    registry.remove(ident);
    return {"OK REMOVE id=" + ident};
}

vector<string> OperationEngine::move(const vector<string>& args) {
    require_args(args, 2);
    string ident = parse_ident(args[0], 16);
    i64 distance = parse_int(args[1], 1, 1000);
    Ninja* ninja = registry.get(ident);
    if (ninja == nullptr) {
        throw ProtocolError{"NOT_FOUND"};
    }
    if (ninja->hp <= 0) {
        throw ProtocolError{"DOWN"};
    }
    i64 cost = (distance + 4) / 5;
    if (ninja->stamina < cost) {
        throw ProtocolError{"NO_STAMINA"};
    }
    int before_rank = tier_rank(ninja->score);
    Ninja before = clone_ninja(*ninja);
    journal.record(MutationKind::SET, ident, &before);

    ninja->stamina -= cost;
    ninja->hp = max<i64>(0, ninja->hp - distance / 50);
    ninja->score += distance * 2 + ninja->stealth / 10;
    ninja->missions += 1;
    ninja->status = status_for(ninja->hp);

    vector<string> lines;
    lines.push_back("OK MOVE id=" + ident + " score=" + to_string(ninja->score) +
                    " hp=" + to_string(ninja->hp) + " stamina=" +
                    to_string(ninja->stamina) + " missions=" +
                    to_string(ninja->missions));
    if (tier_rank(ninja->score) > before_rank) {
        lines.push_back("ALERT PROMOTED id=" + ident + " tier=" +
                        tier_for(ninja->score));
    }
    if (ninja->stamina <= 10) {
        lines.push_back("ALERT STAMINA_LOW id=" + ident);
    }
    if (ninja->hp > 0 && ninja->hp <= 20) {
        lines.push_back("ALERT HP_LOW id=" + ident);
    }
    if (ninja->hp == 0) {
        lines.push_back("ALERT DOWN id=" + ident);
    }
    return lines;
}

vector<string> OperationEngine::rollback(const vector<string>& args) {
    require_args(args, 1);
    i64 steps = parse_int(args[0], 1, 1000);
    i64 undone = journal.rollback(steps, registry);
    return {"OK ROLLBACK steps=" + to_string(undone) +
            " remaining=" + to_string(journal.depth())};
}

}  // namespace engine
