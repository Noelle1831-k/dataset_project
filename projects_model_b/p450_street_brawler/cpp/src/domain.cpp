#include "common.hpp"
using namespace std;
using namespace engine;

string Fighter::line() const {
  ostringstream out;
  out << "FIGHTER id=" << id << " hp=" << hp << " maxhp=" << maxHp
      << " atk=" << attack << " status=" << status << " guard=" << guard
      << " meter=" << meter << " score=" << score << " kos=" << kos;
  return out.str();
}

Fighter engine::domCreateFighter(const string &id, i64 hp, i64 maxHp, i64 attack) {
  Fighter fighter;
  fighter.id = id;
  fighter.hp = hp;
  fighter.maxHp = maxHp;
  fighter.attack = attack;
  return fighter;
}

bool engine::domValidGuard(const string &mode) {
  return mode == kGuardNone || mode == kGuardHold || mode == kGuardDodge;
}

int engine::domStanceDivisor(Fighter &target) {
  int divisor = 1;
  if (target.guard == kGuardHold) divisor = 2;
  else if (target.guard == kGuardDodge) divisor = 4;
  target.guard = kGuardNone;
  return divisor;
}

void engine::domApplyDamage(Fighter &attacker, Fighter &target, i64 damage) {
  target.hp -= damage;
  if (target.hp < 0) target.hp = 0;
  attacker.score += damage;
  if (target.hp == 0) {
    target.status = kKo;
    target.guard = kGuardNone;
    attacker.kos += 1;
    attacker.score += kKnockoutBonus;
  }
}
