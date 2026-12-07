#include "../src/common.hpp"
using namespace std;
namespace engine {

OperationEngine::OperationEngine(Repository& repo, Journal& journal) : repo_(repo), journal_(journal) {}

Status OperationEngine::deploy(const vector<string>& args, vector<string>& lines) {
    if (args.size() != 5) return Status::Syntax;
    string ident, role;
    i64 hp = 0, fuel = 0, ammo = 0;
    if (!parseIdent(args[0], ident) || !parseRole(args[1], role)
        || !parseInteger(args[2], 1, 120, hp)
        || !parseInteger(args[3], 0, 100, fuel)
        || !parseInteger(args[4], 0, 40, ammo)) return Status::BadArg;
    if (repo_.find(ident) != nullptr) return Status::Duplicate;
    Unit unit;
    if (!buildUnit(ident, role, hp, fuel, ammo, unit)) return Status::BadArg;
    journal_.record(repo_, "DEPLOY");
    repo_.add(unit);
    repo_.operations += 1;
    lines.push_back("OK DEPLOY id=" + ident + " role=" + role + " hp=" + to_string(hp)
        + " fuel=" + to_string(fuel) + " ammo=" + to_string(ammo)
        + " score=0 status=" + unit.status);
    return Status::Ok;
}

Status OperationEngine::engage(const vector<string>& args, vector<string>& lines) {
    if (args.size() != 2) return Status::Syntax;
    string ident;
    i64 threat = 0;
    if (!parseIdent(args[0], ident) || !parseInteger(args[1], 1, 5, threat)) return Status::BadArg;
    Unit *unit = repo_.find(ident);
    if (unit == nullptr) return Status::NotFound;
    if (unit->status == "DOWN") return Status::Down;
    if (unit->fuel < threat) return Status::Fuel;
    if (unit->ammo < 2) return Status::Ammo;
    journal_.record(repo_, "ENGAGE");
    i64 gain = engageEffect(*unit, threat);
    repo_.sorties += 1;
    repo_.operations += 1;
    lines.push_back("OK ENGAGE id=" + ident + " threat=" + to_string(threat)
        + " gain=" + to_string(gain) + " score=" + to_string(unit->score)
        + " hp=" + to_string(unit->hp) + " fuel=" + to_string(unit->fuel)
        + " ammo=" + to_string(unit->ammo) + " status=" + unit->status);
    return Status::Ok;
}

Status OperationEngine::supply(const vector<string>& args, vector<string>& lines) {
    if (args.size() != 3) return Status::Syntax;
    string ident;
    i64 fuel = 0, ammo = 0;
    if (!parseIdent(args[0], ident) || !parseInteger(args[1], 0, 100, fuel)
        || !parseInteger(args[2], 0, 40, ammo)) return Status::BadArg;
    if (fuel == 0 && ammo == 0) return Status::BadArg;
    Unit *unit = repo_.find(ident);
    if (unit == nullptr) return Status::NotFound;
    if (unit->status == "DOWN") return Status::Down;
    journal_.record(repo_, "SUPPLY");
    supplyEffect(*unit, fuel, ammo);
    repo_.operations += 1;
    lines.push_back("OK SUPPLY id=" + ident + " fuel=" + to_string(unit->fuel)
        + " ammo=" + to_string(unit->ammo) + " status=" + unit->status);
    return Status::Ok;
}
}
