#include "common.hpp"

namespace engine {

Hero dom_makeHero(const std::string& hid, const std::string& name, i64 power,
                  i64 agility, i64 energy) {
  Hero hero;
  hero.hid = hid;
  hero.name = name;
  hero.power = power;
  hero.agility = agility;
  hero.energy = energy;
  hero.energyMax = energy;
  return hero;
}

Villain dom_makeVillain(const std::string& vid, i64 hp, i64 armor, i64 threat) {
  Villain villain;
  villain.vid = vid;
  villain.hp = hp;
  villain.hpMax = hp;
  villain.armor = armor;
  villain.threat = threat;
  return villain;
}

bool dom_heroInvariant(const Hero& hero) {
  return hero.energy >= 0 && hero.energy <= hero.energyMax
      && hero.strikes >= 0 && hero.totalDamage >= 0;
}

bool dom_villainInvariant(const Villain& villain) {
  return villain.hp >= 0 && villain.hp <= villain.hpMax;
}

bool dom_villainDefeated(const Villain& villain) {
  return villain.hp == 0;
}

i64 dom_comboCost(i64 combo) {
  return 3 + combo * 2;
}

i64 dom_rawPower(i64 power, i64 agility, i64 combo) {
  return power * 100 + agility * combo * 7 + combo * combo * 3;
}

i64 dom_armorReduce(i64 raw, i64 armor) {
  return raw * (10000 - armor) / 10000;
}

i64 dom_critScale(i64 effective, i64 combo) {
  if (combo >= CRIT_COMBO) {
    return effective * 3 / 2;
  }
  return effective;
}

i64 dom_strikeDamage(i64 power, i64 agility, i64 combo, i64 armor, i64 hp) {
  const i64 effective = dom_critScale(dom_armorReduce(dom_rawPower(power, agility, combo), armor), combo);
  return effective < hp ? effective : hp;
}

}  // namespace engine
