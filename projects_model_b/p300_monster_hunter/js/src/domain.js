"use strict";

const WEAPONS = { bone: 1, iron: 2, steel: 3, crystal: 4, dragon: 5 };
const ARMORS = { leather: 1, chain: 2, plate: 3, rune: 4, mythic: 5 };
const TACTICS = { strike: 8, trap: 14, ambush: 20 };
const ZONES = ["forest", "desert", "volcano"];
const RANK_MAX = 5;
const TIER_MAX = 5;
const INITIAL_COINS = 300;
const CRAFT_UNIT_COST = 150;
const MONSTERS = Object.freeze([
  Object.freeze({ id: "M001", zone: "forest", threat: 40, reward: 180 }),
  Object.freeze({ id: "M002", zone: "forest", threat: 75, reward: 340 }),
  Object.freeze({ id: "M003", zone: "desert", threat: 110, reward: 520 }),
  Object.freeze({ id: "M004", zone: "desert", threat: 160, reward: 760 }),
  Object.freeze({ id: "M005", zone: "volcano", threat: 210, reward: 1050 }),
  Object.freeze({ id: "M006", zone: "volcano", threat: 270, reward: 1400 }),
]);

function monsterCatalog() {
  return MONSTERS.map((monster) => ({ ...monster }));
}

function createHunter(hunterId, weapon, armor, rank) {
  return {
    id: hunterId,
    weapon,
    armor,
    rank,
    hunts: 0,
    score: 0,
    coins: INITIAL_COINS,
  };
}

function attackPower(hunter, tactic) {
  return (
    25 +
    WEAPONS[hunter.weapon] * 14 +
    ARMORS[hunter.armor] * 7 +
    hunter.rank * 10 +
    TACTICS[tactic]
  );
}

function huntRewards(hunter, monster, tactic) {
  if (attackPower(hunter, tactic) >= monster.threat) {
    return {
      won: true,
      scoreGain: monster.reward,
      coinGain: Math.floor(monster.reward / 2),
    };
  }
  return {
    won: false,
    scoreGain: Math.floor(monster.threat / 10),
    coinGain: Math.floor(monster.threat / 20),
  };
}

function rankAfterHunt(currentRank, hunts) {
  if (hunts % 3 !== 0) {
    return currentRank;
  }
  return Math.min(RANK_MAX, currentRank + 1);
}

function tierName(table, tier) {
  for (const name of Object.keys(table)) {
    if (table[name] === tier) {
      return name;
    }
  }
  return "unknown";
}

module.exports = {
  WEAPONS,
  ARMORS,
  TACTICS,
  ZONES,
  RANK_MAX,
  TIER_MAX,
  INITIAL_COINS,
  CRAFT_UNIT_COST,
  monsterCatalog,
  createHunter,
  attackPower,
  huntRewards,
  rankAfterHunt,
  tierName,
};
