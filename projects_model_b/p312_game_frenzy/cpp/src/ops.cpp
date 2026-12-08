#include "common.hpp"

#include <cctype>

using namespace std;
using namespace engine;

namespace {

string upper_copy(const string& text) {
    string result = text;
    for (char& character : result) {
        character = static_cast<char>(
            toupper(static_cast<unsigned char>(character)));
    }
    return result;
}

}  // namespace

OperationEngine::OperationEngine(Registry& registry, Journal& journal)
    : registry_(registry), journal_(journal) {}

void OperationEngine::frame() {
    journal_.push(registry_.snapshot());
}

OpResult OperationEngine::init(const map<string, string>& args) {
    vector<string> none;
    string error;
    if (!check_keys(args, none, none, error)) {
        return make_error(error);
    }
    registry_.reset();
    journal_.clear();
    return make_ok({"OK INIT"});
}

OpResult OperationEngine::register_fighter(const map<string, string>& args) {
    vector<string> required{"id", "role"};
    string error;
    if (!check_keys(args, required, required, error)) {
        return make_error(error);
    }
    string pid = args.at("id");
    if (!valid_id(pid)) {
        return make_error("BAD_ID");
    }
    string role = upper_copy(args.at("role"));
    Player player;
    if (!build_player(pid, role, player, error)) {
        return make_error(error);
    }
    if (registry_.find(pid) != nullptr) {
        return make_error("DUP_ID");
    }
    frame();
    if (!registry_.add(player, error)) {
        return make_error(error);
    }
    return make_ok({"OK REGISTER id=" + pid + " role=" + role + " hp="
                    + to_string(player.hp) + " atk=" + to_string(player.atk)
                    + " def=" + to_string(player.defense)});
}

OpResult OperationEngine::equip(const map<string, string>& args) {
    vector<string> required{"id", "item"};
    string error;
    if (!check_keys(args, required, required, error)) {
        return make_error(error);
    }
    string pid = args.at("id");
    if (!valid_id(pid)) {
        return make_error("BAD_ID");
    }
    Player* player = registry_.find(pid);
    if (player == nullptr) {
        return make_error("NO_PLAYER");
    }
    string item = upper_copy(args.at("item"));
    if (!gear_exists(item)) {
        return make_error("UNKNOWN_ITEM");
    }
    frame();
    if (!apply_gear(*player, item, error)) {
        return make_error(error);
    }
    return make_ok({"OK EQUIP id=" + pid + " item=" + item + " atk="
                    + to_string(player->atk) + " def="
                    + to_string(player->defense) + " hp="
                    + to_string(player->hp) + " max="
                    + to_string(player->max_hp)});
}

OpResult OperationEngine::strike(const map<string, string>& args) {
    vector<string> required{"attacker", "target"};
    string error;
    if (!check_keys(args, required, required, error)) {
        return make_error(error);
    }
    string attacker_id = args.at("attacker");
    string target_id = args.at("target");
    if (!valid_id(attacker_id) || !valid_id(target_id)) {
        return make_error("BAD_ID");
    }
    if (attacker_id == target_id) {
        return make_error("SELF_TARGET");
    }
    Player* attacker = registry_.find(attacker_id);
    if (attacker == nullptr) {
        return make_error("NO_ACTOR");
    }
    Player* target = registry_.find(target_id);
    if (target == nullptr) {
        return make_error("NO_TARGET");
    }
    if (!is_alive(*attacker) || !is_alive(*target)) {
        return make_error("KO");
    }
    frame();
    i64 damage = strike_damage(*attacker, *target);
    target->hp -= damage;
    if (target->hp < 0) {
        target->hp = 0;
    }
    attacker->score += damage;
    i64 knockout = 0;
    if (!is_alive(*target)) {
        knockout = 1;
        attacker->score += 100;
        ++attacker->kos;
        ++attacker->wins;
        ++target->losses;
    }
    registry_.advance(1);
    return make_ok({"OK STRIKE tick=" + to_string(registry_.tick())
                    + " atk=" + attacker_id + " tgt=" + target_id + " dmg="
                    + to_string(damage) + " hp=" + to_string(target->hp)
                    + " ko=" + to_string(knockout) + " score="
                    + to_string(attacker->score)});
}

OpResult OperationEngine::step(const map<string, string>& args) {
    vector<string> required{"n"};
    string error;
    if (!check_keys(args, required, required, error)) {
        return make_error(error);
    }
    i64 amount = 0;
    if (!parse_i64(args.at("n"), 1, 50, amount, error)) {
        return make_error(error);
    }
    frame();
    registry_.advance(amount);
    i64 healed = 0;
    for (const Player& entry : registry_.ordered()) {
        if (!is_alive(entry)) {
            continue;
        }
        Player* live = registry_.find(entry.pid);
        i64 old_hp = live->hp;
        live->hp = min(live->max_hp, live->hp + amount * 2);
        healed += live->hp - old_hp;
    }
    return make_ok({"OK STEP n=" + to_string(amount) + " tick="
                    + to_string(registry_.tick()) + " healed="
                    + to_string(healed) + " alive="
                    + to_string(registry_.alive_count())});
}

OpResult OperationEngine::rollback(const map<string, string>& args) {
    vector<string> required{"n"};
    string error;
    if (!check_keys(args, required, required, error)) {
        return make_error(error);
    }
    i64 amount = 0;
    if (!parse_i64(args.at("n"), 1, 1000000, amount, error)) {
        return make_error(error);
    }
    Snapshot restored;
    if (!journal_.undo(amount, restored, error)) {
        return make_error(error);
    }
    registry_.restore(restored);
    return make_ok({"OK ROLLBACK n=" + to_string(amount) + " tick="
                    + to_string(registry_.tick()) + " players="
                    + to_string(registry_.count())});
}
