#include "common.hpp"

using namespace std;

namespace engine {

static Snapshot capture(Engine &engine) {
    Snapshot state;
    state.player = engine.player;
    state.enemies = engine.registry.snapshot();
    state.score = engine.score;
    state.kills = engine.kills;
    state.tick = engine.tick;
    return state;
}

static void restore(Engine &engine, const Snapshot &state) {
    engine.player = state.player;
    engine.registry.restore(state.enemies);
    engine.score = state.score;
    engine.kills = state.kills;
    engine.tick = state.tick;
}

static void record(Engine &engine) {
    engine.journal.record(capture(engine));
}

static bool op_init(Engine &engine, const map<string, string> &tokens,
                    vector<string> &lines) {
    if (engine.initialized) {
        lines.push_back("ERR STATE");
        return false;
    }
    string err = lex_keys(tokens, {"hp", "ammo", "armor", "sector", "wave"});
    if (!err.empty()) {
        lines.push_back("ERR " + err);
        return false;
    }
    int hp = 0;
    int ammo = 0;
    int armor = 0;
    int sector = 0;
    int wave = 0;
    i64 value = 0;
    bool ok = lex_int(tokens.at("hp"), 1, HP_CAP, value);
    hp = static_cast<int>(value);
    ok = ok && lex_int(tokens.at("ammo"), 0, AMMO_CAP, value);
    ammo = static_cast<int>(value);
    ok = ok && lex_int(tokens.at("armor"), 0, ARMOR_CAP, value);
    armor = static_cast<int>(value);
    ok = ok && lex_int(tokens.at("sector"), 0, MAX_SECTOR, value);
    sector = static_cast<int>(value);
    ok = ok && lex_int(tokens.at("wave"), 1, 9, value);
    wave = static_cast<int>(value);
    if (!ok) {
        lines.push_back("ERR BAD_ARG");
        return false;
    }
    engine.player = dom_build_player(hp, ammo, armor, sector, wave);
    engine.registry.clear();
    engine.journal.clear();
    engine.score = 0;
    engine.kills = 0;
    engine.tick = 0;
    engine.initialized = true;
    record(engine);
    ostringstream out;
    out << "OK INIT hp=" << engine.player.hp << " ammo=" << engine.player.ammo
        << " armor=" << engine.player.armor << " sector=" << engine.player.sector
        << " wave=" << engine.player.base_wave;
    lines.push_back(out.str());
    return true;
}

static bool op_spawn(Engine &engine, const map<string, string> &tokens,
                     vector<string> &lines) {
    string err = lex_keys(tokens, {"id", "kind", "hp", "threat", "sector"});
    if (!err.empty()) {
        lines.push_back("ERR " + err);
        return false;
    }
    i64 hp = 0;
    i64 threat = 0;
    i64 sector = 0;
    if (!lex_ident(tokens.at("id")) ||
        !lex_choice(tokens.at("kind"), dom_kinds()) ||
        !lex_int(tokens.at("hp"), 1, HP_CAP, hp) ||
        !lex_int(tokens.at("threat"), 1, 20, threat) ||
        !lex_int(tokens.at("sector"), 0, MAX_SECTOR, sector)) {
        lines.push_back("ERR BAD_ARG");
        return false;
    }
    ++engine.tick;
    Enemy enemy = dom_build_enemy(tokens.at("id"), tokens.at("kind"),
                                  static_cast<int>(hp), static_cast<int>(threat),
                                  static_cast<int>(sector), engine.tick);
    string code = engine.registry.add(enemy);
    if (!code.empty()) {
        --engine.tick;
        lines.push_back("ERR " + code);
        return false;
    }
    record(engine);
    ostringstream out;
    out << "OK SPAWN id=" << enemy.ident << " kind=" << enemy.kind
        << " hp=" << enemy.hp << " threat=" << enemy.threat
        << " sector=" << enemy.sector
        << " active=" << engine.registry.active_count();
    lines.push_back(out.str());
    return true;
}

static bool op_engage(Engine &engine, const map<string, string> &tokens,
                      vector<string> &lines) {
    string err = lex_keys(tokens, {"id", "weapon", "power"});
    if (!err.empty()) {
        lines.push_back("ERR " + err);
        return false;
    }
    i64 power = 0;
    if (!lex_ident(tokens.at("id")) ||
        !lex_choice(tokens.at("weapon"), dom_weapons()) ||
        !lex_int(tokens.at("power"), 1, 9, power)) {
        lines.push_back("ERR BAD_ARG");
        return false;
    }
    Enemy *enemy = engine.registry.get(tokens.at("id"));
    if (enemy == nullptr) {
        lines.push_back("ERR NOT_FOUND");
        return false;
    }
    if (!engine.player.alive()) {
        lines.push_back("ERR STATE");
        return false;
    }
    if (!enemy->active) {
        lines.push_back("ERR INACTIVE");
        return false;
    }
    const Weapon &spec = dom_weapon(tokens.at("weapon"));
    int distance = engine.player.sector - enemy->sector;
    if (distance < 0) {
        distance = -distance;
    }
    if (distance > spec.reach) {
        lines.push_back("ERR RANGE");
        return false;
    }
    if (engine.player.ammo < spec.cost) {
        lines.push_back("ERR AMMO");
        return false;
    }
    engine.player.ammo -= spec.cost;
    int damage = static_cast<int>(power) * spec.multiplier;
    enemy->hp = max(0, enemy->hp - damage);
    bool killed = enemy->hp <= 0;
    int retaliation = 0;
    if (killed) {
        enemy->active = false;
        ++engine.kills;
        int wave = dom_current_wave(engine.player, engine.kills);
        i64 gain = (20 + 2 * enemy->max_hp + 3 * enemy->threat +
                    4 * static_cast<int>(power)) * static_cast<i64>(wave);
        engine.score += gain;
    } else {
        int raw = enemy->threat * 2;
        retaliation = max(0, raw - engine.player.armor / 10);
        engine.player.hp = max(0, engine.player.hp - retaliation);
        if (raw > 0) {
            engine.player.armor = max(0, engine.player.armor - 1);
        }
    }
    ++engine.tick;
    record(engine);
    ostringstream out;
    out << "OK ENGAGE id=" << enemy->ident << " damage=" << damage
        << " killed=" << (killed ? 1 : 0) << " hp_left=" << enemy->hp
        << " score=" << engine.score << " hp=" << engine.player.hp
        << " ammo=" << engine.player.ammo
        << " wave=" << dom_current_wave(engine.player, engine.kills)
        << " retaliation=" << retaliation;
    lines.push_back(out.str());
    return true;
}

static bool op_supply(Engine &engine, const map<string, string> &tokens,
                      vector<string> &lines) {
    string err = lex_keys(tokens, {"kind", "amount"});
    if (!err.empty()) {
        lines.push_back("ERR " + err);
        return false;
    }
    i64 amount = 0;
    if (!lex_choice(tokens.at("kind"), dom_supplies()) ||
        !lex_int(tokens.at("amount"), 1, 50, amount)) {
        lines.push_back("ERR BAD_ARG");
        return false;
    }
    if (!engine.player.alive()) {
        lines.push_back("ERR STATE");
        return false;
    }
    const string &kind = tokens.at("kind");
    int cap = 0;
    string field = dom_supply_field(kind, cap);
    int *slot = field == "hp" ? &engine.player.hp
             : (field == "ammo" ? &engine.player.ammo : &engine.player.armor);
    if (*slot + static_cast<int>(amount) > cap) {
        lines.push_back("ERR CAP");
        return false;
    }
    i64 cost = dom_supply_price(kind) * amount;
    if (engine.score < cost) {
        lines.push_back("ERR SCORE");
        return false;
    }
    engine.score -= cost;
    *slot += static_cast<int>(amount);
    ++engine.tick;
    record(engine);
    ostringstream out;
    out << "OK SUPPLY kind=" << kind << " amount=" << amount
        << " hp=" << engine.player.hp << " ammo=" << engine.player.ammo
        << " armor=" << engine.player.armor << " score=" << engine.score;
    lines.push_back(out.str());
    return true;
}

static bool op_rollback(Engine &engine, const map<string, string> &tokens,
                        vector<string> &lines) {
    string err = lex_keys(tokens, {"steps"});
    if (!err.empty()) {
        lines.push_back("ERR " + err);
        return false;
    }
    i64 steps = 0;
    if (!lex_int(tokens.at("steps"), 1, 10, steps)) {
        lines.push_back("ERR BAD_ARG");
        return false;
    }
    Snapshot state;
    if (!engine.journal.rollback(static_cast<int>(steps), state)) {
        lines.push_back("ERR RANGE");
        return false;
    }
    restore(engine, state);
    ostringstream out;
    out << "OK ROLLBACK steps=" << steps << " tick=" << engine.tick
        << " score=" << engine.score << " hp=" << engine.player.hp
        << " kills=" << engine.kills;
    lines.push_back(out.str());
    return true;
}

static bool op_report(Engine &engine, const map<string, string> &tokens,
                      vector<string> &lines) {
    auto mode_it = tokens.find("mode");
    string mode = mode_it == tokens.end() ? "" : mode_it->second;
    if (mode == "state") {
        if (!lex_keys(tokens, {"mode"}).empty()) {
            lines.push_back("ERR BAD_ARG");
            return false;
        }
        lines.push_back(met_state(engine.player, engine.score, engine.kills,
                                  dom_current_wave(engine.player, engine.kills),
                                  engine.tick, engine.registry));
        return true;
    }
    if (mode == "summary") {
        if (!lex_keys(tokens, {"mode"}).empty()) {
            lines.push_back("ERR BAD_ARG");
            return false;
        }
        lines.push_back(met_summary(engine.player, engine.registry, engine.score,
                                    engine.kills, engine.tick));
        return true;
    }
    if (mode == "filter") {
        string error;
        vector<string> produced;
        if (!search_filter(engine.registry, tokens, produced, error)) {
            lines.push_back("ERR " + error);
            return false;
        }
        lines.insert(lines.end(), produced.begin(), produced.end());
        return true;
    }
    lines.push_back("ERR BAD_ARG");
    return false;
}

bool Engine::handle(const string &command,
                    const map<string, string> &tokens,
                    vector<string> &lines) {
    if (command == "INIT") {
        return op_init(*this, tokens, lines);
    }
    if (!initialized) {
        lines.push_back("ERR NOT_INIT");
        return false;
    }
    if (command == "SPAWN") {
        return op_spawn(*this, tokens, lines);
    }
    if (command == "ENGAGE") {
        return op_engage(*this, tokens, lines);
    }
    if (command == "SUPPLY") {
        return op_supply(*this, tokens, lines);
    }
    if (command == "ROLLBACK") {
        return op_rollback(*this, tokens, lines);
    }
    if (command == "REPORT") {
        return op_report(*this, tokens, lines);
    }
    lines.push_back("ERR UNKNOWN_CMD");
    return false;
}

}  // namespace engine
