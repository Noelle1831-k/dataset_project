#include "common.hpp"
using namespace std;
using namespace engine;

OperationEngine::OperationEngine() = default;

Snapshot OperationEngine::capture() const {
  return Snapshot{config_, registry_.snapshot()};
}

int OperationEngine::commit() { return journal_.commit(capture()); }

Status OperationEngine::execute(const ParsedLine &parsed, vector<string> &lines) {
  if (parsed.command == "INIT") return init(parsed.args, lines);
  if (!ready_) return Status::NotReady;
  if (parsed.command == "SPAWN") return spawn(parsed.args, lines);
  if (parsed.command == "STRIKE") return strike(parsed.args, lines);
  if (parsed.command == "GUARD") return guard(parsed.args, lines);
  if (parsed.command == "SPECIAL") return special(parsed.args, lines);
  if (parsed.command == "REPORT") return srchReport(registry_, parsed.args, lines);
  if (parsed.command == "UNDO") return undo(parsed.args, lines);
  return Status::Unknown;
}

Status OperationEngine::init(const map<string, string> &args, vector<string> &lines) {
  Status status = lexRequireKeys(args, {"rounds", "maxhp", "combo"}, {});
  if (status != Status::Ok) return status;
  i64 rounds = 0, maxhp = 0, combo = 0;
  if ((status = lexReadInt(args, "rounds", 1, 20, false, 3, rounds)) != Status::Ok) return status;
  if ((status = lexReadInt(args, "maxhp", 10, 500, false, 100, maxhp)) != Status::Ok) return status;
  if ((status = lexReadInt(args, "combo", 1, 5, false, 2, combo)) != Status::Ok) return status;
  config_ = Config{rounds, maxhp, combo};
  registry_.reset();
  ready_ = true;
  int revision = journal_.reset(capture());
  ostringstream out;
  out << "OK INIT rounds=" << rounds << " maxhp=" << maxhp << " combo=" << combo
      << " revision=" << revision;
  lines.push_back(out.str());
  return Status::Ok;
}

Status OperationEngine::spawn(const map<string, string> &args, vector<string> &lines) {
  Status status = lexRequireKeys(args, {"id", "hp", "atk"}, {"id", "atk"});
  if (status != Status::Ok) return status;
  string id;
  if ((status = lexReadText(args, "id", true, "", id)) != Status::Ok) return status;
  if ((status = lexValidateId(id)) != Status::Ok) return status;
  i64 attack = 0, hp = 0;
  if ((status = lexReadInt(args, "atk", 1, 100, true, 0, attack)) != Status::Ok) return status;
  if ((status = lexReadInt(args, "hp", 1, 500, false, config_.maxhp, hp)) != Status::Ok) return status;
  if (registry_.find(id) != nullptr) return Status::Exists;
  registry_.add(domCreateFighter(id, hp, config_.maxhp, attack));
  int revision = commit();
  ostringstream out;
  out << "OK SPAWN id=" << id << " hp=" << hp << " atk=" << attack
      << " revision=" << revision;
  lines.push_back(out.str());
  return Status::Ok;
}

Status OperationEngine::resolvePair(const map<string, string> &args,
                                    Fighter *&attacker, Fighter *&target) {
  string attackerId, targetId;
  Status status = lexReadText(args, "attacker", true, "", attackerId);
  if (status != Status::Ok) return status;
  if ((status = lexReadText(args, "target", true, "", targetId)) != Status::Ok) return status;
  attacker = registry_.find(attackerId);
  target = registry_.find(targetId);
  if (attacker == nullptr || target == nullptr) return Status::NotFound;
  if (attackerId == targetId) return Status::State;
  if (attacker->status != kActive || target->status != kActive) return Status::State;
  return Status::Ok;
}

Status OperationEngine::strike(const map<string, string> &args, vector<string> &lines) {
  Status status = lexRequireKeys(args, {"attacker", "target", "power", "combo"},
                                 {"attacker", "target", "power", "combo"});
  if (status != Status::Ok) return status;
  Fighter *attacker = nullptr;
  Fighter *target = nullptr;
  if ((status = resolvePair(args, attacker, target)) != Status::Ok) return status;
  i64 power = 0, combo = 0;
  if ((status = lexReadInt(args, "power", 0, 200, true, 0, power)) != Status::Ok) return status;
  if ((status = lexReadInt(args, "combo", 1, 5, true, 0, combo)) != Status::Ok) return status;
  i64 damage = power * (100 + combo * 20) / 100;
  damage /= domStanceDivisor(*target);
  domApplyDamage(*attacker, *target, damage);
  attacker->meter = min(kMaxMeter, attacker->meter + combo * 10);
  string loud = combo >= config_.combo ? "yes" : "no";
  int revision = commit();
  ostringstream out;
  out << "OK STRIKE attacker=" << attacker->id << " target=" << target->id
      << " damage=" << damage << " hp=" << target->hp << " combo=" << loud
      << " meter=" << attacker->meter << " score=" << attacker->score
      << " revision=" << revision;
  lines.push_back(out.str());
  return Status::Ok;
}

Status OperationEngine::guard(const map<string, string> &args, vector<string> &lines) {
  Status status = lexRequireKeys(args, {"id", "mode"}, {"id", "mode"});
  if (status != Status::Ok) return status;
  string id, mode;
  if ((status = lexReadText(args, "id", true, "", id)) != Status::Ok) return status;
  if ((status = lexReadText(args, "mode", true, "", mode)) != Status::Ok) return status;
  Fighter *fighter = registry_.find(id);
  if (fighter == nullptr) return Status::NotFound;
  if (fighter->status != kActive) return Status::State;
  if (!domValidGuard(mode)) return Status::BadArg;
  fighter->guard = mode;
  int revision = commit();
  ostringstream out;
  out << "OK GUARD id=" << id << " mode=" << mode << " revision=" << revision;
  lines.push_back(out.str());
  return Status::Ok;
}

Status OperationEngine::special(const map<string, string> &args, vector<string> &lines) {
  Status status = lexRequireKeys(args, {"attacker", "target"}, {"attacker", "target"});
  if (status != Status::Ok) return status;
  Fighter *attacker = nullptr;
  Fighter *target = nullptr;
  if ((status = resolvePair(args, attacker, target)) != Status::Ok) return status;
  if (attacker->meter < kMaxMeter) return Status::Meter;
  i64 damage = attacker->attack * 3 + 25;
  damage /= domStanceDivisor(*target);
  attacker->meter = 0;
  domApplyDamage(*attacker, *target, damage);
  int revision = commit();
  ostringstream out;
  out << "OK SPECIAL attacker=" << attacker->id << " target=" << target->id
      << " damage=" << damage << " hp=" << target->hp << " meter=0 score="
      << attacker->score << " revision=" << revision;
  lines.push_back(out.str());
  return Status::Ok;
}

Status OperationEngine::undo(const map<string, string> &args, vector<string> &lines) {
  Status status = lexRequireKeys(args, {"steps"}, {"steps"});
  if (status != Status::Ok) return status;
  i64 rawSteps = 0;
  if ((status = lexReadInt(args, "steps", 1, 1599, true, 0, rawSteps)) != Status::Ok) return status;
  Snapshot restored;
  if (!journal_.undo(static_cast<int>(rawSteps), restored)) return Status::Range;
  config_ = restored.config;
  registry_.restore(restored.fighters);
  ostringstream out;
  out << "OK UNDO steps=" << rawSteps << " revision=" << journal_.revision()
      << " fighters=" << registry_.count();
  lines.push_back(out.str());
  return Status::Ok;
}
