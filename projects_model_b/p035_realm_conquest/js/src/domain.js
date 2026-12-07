"use strict";
const MAX_REALMS = 8;
const MAX_ARMIES_PER_REALM = 8;
const MAX_RECRUIT = 20000;
const ACTIVE = "active";
const CONQUERED = "conquered";
const HOME = "home";
const DESTROYED = "destroyed";

const ATTACK_TABLE = {
  plain: { plain: 10, forest: -5, hills: 0, marsh: -10 },
  forest: { plain: -10, forest: 10, hills: 5, marsh: 0 },
  hills: { plain: 0, forest: 5, hills: 10, marsh: -5 },
  marsh: { plain: -5, forest: 0, hills: -5, marsh: 10 },
};
const DEFENCE_BONUS = { plain: 0, forest: 15, hills: 25, marsh: 5 };

function createRealm(name, gold, food, garrison, terrain) {
  return { name, gold, food, garrison, terrain, conquered: 0, status: ACTIVE };
}

function createArmy(ident, realm, troops, terrain) {
  return { ident, realm, troops, terrain, status: HOME };
}

function attackPower(troops, training, defenderTerrain) {
  const bonus = ATTACK_TABLE[training][defenderTerrain];
  return Math.floor(troops * (100 + bonus) / 100);
}

function defencePower(garrison, terrain) {
  return Math.floor(garrison * (100 + DEFENCE_BONUS[terrain]) / 100);
}

function resolveBattle(army, defender) {
  const attack = attackPower(army.troops, army.terrain, defender.terrain);
  const defence = defencePower(defender.garrison, defender.terrain);
  if (attack > defence) {
    const losses = Math.min(army.troops, Math.floor(defender.garrison / 3) + 1);
    return {
      victory: true,
      attack,
      defence,
      losses,
      survivors: army.troops - losses,
      lootGold: Math.floor(defender.gold / 4),
      lootFood: Math.floor(defender.food / 4),
      defenderLosses: 0,
    };
  }
  const losses = Math.min(army.troops, Math.max(1, Math.floor(army.troops / 4)));
  return {
    victory: false,
    attack,
    defence,
    losses,
    survivors: army.troops - losses,
    lootGold: 0,
    lootFood: 0,
    defenderLosses: Math.min(defender.garrison, Math.floor(attack * 3 / 1000) + 1),
  };
}

function realmScore(realm, livingTroops) {
  return realm.conquered * 1000 + realm.garrison * 2 +
    Math.floor(realm.gold / 10) + Math.floor(realm.food / 20) + livingTroops;
}

module.exports = {
  MAX_REALMS, MAX_ARMIES_PER_REALM, MAX_RECRUIT, ACTIVE, CONQUERED, HOME,
  DESTROYED, ATTACK_TABLE, DEFENCE_BONUS, createRealm, createArmy, attackPower,
  defencePower, resolveBattle, realmScore,
};
