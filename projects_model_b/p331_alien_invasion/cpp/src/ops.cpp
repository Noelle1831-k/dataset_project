#include "common.hpp"
using namespace std;
using namespace engine;
namespace engine {

void ops_initialize(Engine &engine, const string &base, int difficulty) {
  engine.state = State();
  engine.state.base = base;
  engine.state.difficulty = difficulty;
  engine.state.initialized = true;
  reg_reset(engine.state.registry);
  jrn_clear(engine.journal);
}

OpsResult ops_deploy(Engine &engine, char sector, const string &kind, i64 power) {
  jrn_record(engine.journal, engine.state);
  engine.state.revision += 1;
  OpsResult result;
  result.ok = true;
  result.alien = reg_add(engine.state.registry, sector, kind, power, engine.state.difficulty);
  result.revision = engine.state.revision;
  return result;
}

OpsResult ops_strike(Engine &engine, int ident, const string &weapon) {
  OpsResult result;
  Alien *alien = reg_find(engine.state.registry, ident);
  if (!alien) { result.error = "ERR NOT_FOUND id=" + to_string(ident); return result; }
  if (alien->status != "active") {
    result.error = "ERR ALREADY_DOWN id=" + to_string(ident); return result;
  }
  jrn_record(engine.journal, engine.state);
  engine.state.revision += 1;
  i64 damage = dom_damage(alien->kind, weapon, engine.state.difficulty);
  alien->hp = max<i64>(0, alien->hp - damage);
  if (alien->hp == 0) {
    alien->status = "down";
    result.gain = alien->reward;
    engine.state.score += result.gain;
  }
  result.ok = true; result.alien = alien; result.damage = damage;
  result.total = engine.state.score; result.revision = engine.state.revision;
  return result;
}

RollbackResult ops_rollback(Engine &engine, int steps) {
  RollbackResult result;
  int available = jrn_available(engine.journal);
  if (steps > available) {
    result.error = "ERR BAD_ROLLBACK steps=" + to_string(steps)
      + " available=" + to_string(available);
    return result;
  }
  State restored;
  if (!jrn_rollback(engine.journal, steps, restored)) {
    result.error = "ERR BAD_ROLLBACK steps=" + to_string(steps); return result;
  }
  engine.state = restored;
  result.ok = true; result.revision = engine.state.revision;
  result.active = static_cast<int>(reg_active(engine.state.registry).size());
  result.total = static_cast<int>(engine.state.registry.items.size());
  result.score = engine.state.score;
  return result;
}

}
