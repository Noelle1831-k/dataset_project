#include "common.hpp"

namespace engine {
using namespace std;

OperationEngine::OperationEngine(Registry &repository, Journal &journal)
    : repository_(repository), journal_(journal) {}

void OperationEngine::capture() {
    if (!journal_.capture(repository_.snapshot())) throw CliError("CAPACITY");
}

static i64 role_multiplier(const string &role) {
    if (role == "assault") return 2;
    if (role == "heavy") return 3;
    return 1;
}

string OperationEngine::init_agent(const ArgMap &args) {
    require_keys(args, {"id", "call", "role", "zone", "threat", "ammo", "medkits"},
                 {"id", "call", "role", "zone", "threat", "ammo", "medkits"});
    const i64 id = read_int(args, "id", 1, 999999);
    const string call = read_token(args, "call", true, false);
    const string role = read_choice(args, "role", {"assault", "recon", "support", "heavy"});
    const string zone = read_token(args, "zone", false, true);
    const i64 threat = read_int(args, "threat", 0, 100);
    const i64 ammo = read_int(args, "ammo", 0, 9999);
    const i64 medkits = read_int(args, "medkits", 0, 999);
    if (repository_.contains(id)) throw CliError("DUPLICATE");
    capture();
    repository_.add(build_agent(id, call, role, zone, threat, ammo, medkits));
    ostringstream out;
    out << "OK INIT id=" << id << " status=" << status_for_threat(threat) << " score=0";
    return out.str();
}

string OperationEngine::engage(const ArgMap &args) {
    require_keys(args, {"id", "target", "shots", "power"},
                 {"id", "target", "shots", "power"});
    const i64 id = read_int(args, "id", 1, 999999);
    const string target = read_choice(args, "target", {"grunt", "elite", "boss"});
    const i64 shots = read_int(args, "shots", 1, 100);
    const i64 power = read_int(args, "power", 1, 5);
    Agent *agent = repository_.get(id);
    if (agent == nullptr) throw CliError("NOT_FOUND");
    if (agent->ammo < shots) throw CliError("NO_AMMO");
    i64 hp = 8;
    i64 drop = 5;
    if (target == "elite") {
        hp = 18;
        drop = 10;
    } else if (target == "boss") {
        hp = 40;
        drop = 20;
    }
    const i64 damage = shots * power * role_multiplier(agent->role);
    capture();
    agent->ammo -= shots;
    agent->shots += shots;
    agent->engagements += 1;
    const i64 killed = damage >= hp ? 1 : 0;
    if (killed) {
        agent->kills += 1;
        agent->score += hp * 10 + shots * power;
        apply_threat(*agent, drop);
    } else {
        agent->score += max<i64>(1, damage / 2);
    }
    ostringstream out;
    out << "OK ENGAGE id=" << id << " target=" << target << " kill=" << killed
        << " damage=" << damage << " score=" << agent->score
        << " threat=" << agent->threat << " ammo=" << agent->ammo;
    return out.str();
}

string OperationEngine::resupply(const ArgMap &args) {
    require_keys(args, {"id", "ammo", "medkits"}, {"id", "ammo", "medkits"});
    const i64 id = read_int(args, "id", 1, 999999);
    const i64 ammo_add = read_int(args, "ammo", 0, 500);
    const i64 medkit_add = read_int(args, "medkits", 0, 50);
    if (ammo_add == 0 && medkit_add == 0) throw CliError("BAD_ARG");
    Agent *agent = repository_.get(id);
    if (agent == nullptr) throw CliError("NOT_FOUND");
    capture();
    agent->ammo = min<i64>(9999, agent->ammo + ammo_add);
    agent->medkits = min<i64>(999, agent->medkits + medkit_add);
    ostringstream out;
    out << "OK RESUPPLY id=" << id << " ammo=" << agent->ammo
        << " medkits=" << agent->medkits << " status=" << agent->status;
    return out.str();
}
} // namespace engine
