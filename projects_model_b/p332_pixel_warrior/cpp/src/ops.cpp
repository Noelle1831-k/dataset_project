#include "common.hpp"

namespace engine {

using namespace std;

OperationEngine::OperationEngine() : armed_(false) {
    state_.upgrades["atk"] = 0;
    state_.upgrades["def"] = 0;
    state_.upgrades["spd"] = 0;
}

bool OperationEngine::armed() const {
    return armed_;
}

const RunState &OperationEngine::state() const {
    return state_;
}

const Registry &OperationEngine::registry() const {
    return registry_;
}

Registry &OperationEngine::registry() {
    return registry_;
}

void OperationEngine::snapshot() {
    Snapshot shot;
    shot.state = state_;
    vector<Enemy *> items = registry_.all();
    for (size_t i = 0; i < items.size(); i += 1) {
        shot.items.push_back(*items[i]);
    }
    journal_.record(shot);
}

vector<string> OperationEngine::handle_init(const Args &args) {
    if (!lex_exactly(args, {"weapon"}, {"level"})) {
        return {"ERR BAD_ARG"};
    }
    string weapon = args.at("weapon");
    if (dom_weapon_bonus(weapon) < 0) {
        return {"ERR BAD_ARG"};
    }
    i64 level = 0;
    if (args.count("level") != 0) {
        if (!lex_parse_int(args.at("level"), 0, kMaxLevel, level)) {
            return {"ERR BAD_ARG"};
        }
    }
    state_ = RunState();
    state_.level = level;
    state_.weapon = weapon;
    state_.score = 0;
    state_.kills = 0;
    state_.turn = 0;
    state_.upgrades["atk"] = 0;
    state_.upgrades["def"] = 0;
    state_.upgrades["spd"] = 0;
    vector<Enemy> wave;
    for (i64 eid = 1; eid <= dom_wave_size(level); eid += 1) {
        wave.push_back(dom_make_enemy(eid, level));
    }
    registry_.reset(wave);
    journal_.clear();
    armed_ = true;
    string line = "INIT level=" + to_string(level) + " weapon=" + weapon +
                  " enemies=" + to_string(registry_.size()) +
                  " hp_pool=" + to_string(dom_hp_pool(level));
    return {line};
}

vector<string> OperationEngine::handle_engage(const Args &args) {
    if (!armed_) {
        return {"ERR NO_RUN"};
    }
    if (!lex_exactly(args, {"id", "power"}, {})) {
        return {"ERR BAD_ARG"};
    }
    i64 eid = 0;
    i64 power = 0;
    if (!lex_parse_int(args.at("id"), 1, kMaxEid, eid) ||
        !lex_parse_int(args.at("power"), 1, kMaxPower, power)) {
        return {"ERR BAD_ARG"};
    }
    Enemy *enemy = registry_.get(eid);
    if (enemy == nullptr) {
        return {"ERR NOT_FOUND"};
    }
    if (!enemy->alive) {
        return {"ERR ENEMY_DOWN"};
    }
    snapshot();
    i64 dmg = dom_resolve_damage(power, state_.weapon, state_.upgrades["atk"], enemy->def);
    enemy->hp -= dmg;
    if (enemy->hp < 0) {
        enemy->hp = 0;
    }
    enemy->damage += dmg;
    state_.score += dmg;
    state_.turn += 1;
    vector<string> lines;
    lines.push_back("HIT id=" + to_string(eid) + " dmg=" + to_string(dmg) +
                    " hp=" + to_string(enemy->hp) + " score=" + to_string(state_.score));
    if (enemy->hp == 0) {
        enemy->alive = false;
        i64 bonus = dom_kill_bonus(enemy->max_hp);
        state_.kills += 1;
        state_.score += bonus;
        lines.push_back("KILL id=" + to_string(eid) + " bonus=" + to_string(bonus) +
                        " kills=" + to_string(state_.kills) + " score=" + to_string(state_.score));
        if (registry_.alive_count() == 0) {
            state_.score += kClearBounty;
            lines.push_back("WAVE_CLEAR bonus=" + to_string(kClearBounty) +
                            " score=" + to_string(state_.score));
        }
    }
    return lines;
}

vector<string> OperationEngine::handle_upgrade(const Args &args) {
    if (!armed_) {
        return {"ERR NO_RUN"};
    }
    if (!lex_exactly(args, {"stat"}, {})) {
        return {"ERR BAD_ARG"};
    }
    string stat = args.at("stat");
    if (!dom_is_stat(stat)) {
        return {"ERR BAD_ARG"};
    }
    i64 level = state_.upgrades[stat];
    if (level >= kMaxUpgrade) {
        return {"ERR BAD_ARG"};
    }
    i64 cost = dom_upgrade_cost(level);
    if (state_.score < cost) {
        return {"ERR LOW_SCORE"};
    }
    snapshot();
    state_.score -= cost;
    state_.upgrades[stat] = level + 1;
    state_.turn += 1;
    return {"UPGRADE stat=" + stat + " level=" + to_string(level + 1) +
            " cost=" + to_string(cost) + " score=" + to_string(state_.score)};
}

vector<string> OperationEngine::handle_rollback(const Args &args) {
    if (!armed_) {
        return {"ERR NO_RUN"};
    }
    if (!lex_exactly(args, {"steps"}, {})) {
        return {"ERR BAD_ARG"};
    }
    i64 steps = 0;
    if (!lex_parse_int(args.at("steps"), 1, kMaxSteps, steps)) {
        return {"ERR BAD_ARG"};
    }
    Snapshot shot;
    if (!journal_.rollback(static_cast<size_t>(steps), shot)) {
        return {"ERR NO_HISTORY"};
    }
    state_ = shot.state;
    registry_.load(shot.items);
    return {"ROLLBACK steps=" + to_string(steps) + " score=" + to_string(state_.score) +
            " kills=" + to_string(state_.kills) + " turn=" + to_string(state_.turn) +
            " alive=" + to_string(registry_.alive_count())};
}

}  // namespace engine
