"use strict";

const STRUCTURE_TYPES = ["castle", "farm", "market", "barracks", "wall"];
const STRUCTURE_INDEX = { castle: 0, farm: 1, market: 2, barracks: 3, wall: 4 };
const COST_GOLD = [200, 50, 120, 100, 0];
const COST_WOOD = [50, 40, 60, 30, 30];
const COST_STONE = [150, 0, 0, 60, 80];
const SCORE_PER_LEVEL = [120, 30, 45, 50, 25];
const DEFENSE_PER_LEVEL = [40, 0, 0, 15, 25];

const STANCE_NAMES = ["neutral", "war", "ally"];
const STANCE_INDEX = { neutral: 0, war: 1, ally: 2 };
const STANCE_NEUTRAL = 0;
const STANCE_ALLY = 2;

const MAX_LEVEL = 5;
const MAX_STRUCTURES = 40;
const MAX_TREATIES = 32;
const MAX_TURNS = 50;
const MAX_POP = 999;
const MAX_ARMY = 9999;
const RESOURCE_CAP = 999999;
const JOURNAL_LIMIT = 64;

function createKingdom() {
  return {
    initialized: false,
    turn: 0,
    gold: 0,
    food: 0,
    wood: 0,
    stone: 0,
    pop: 0,
    army: 0,
    nextId: 1,
    wins: 0,
    losses: 0,
    famines: 0,
    structures: [],
    treaties: {},
  };
}

function structureScore(item) {
  return SCORE_PER_LEVEL[item.kind] * item.level;
}

function structureDefense(item) {
  return DEFENSE_PER_LEVEL[item.kind] * item.level;
}

function kingdomDefense(realm) {
  let total = 0;
  for (let index = 0; index < realm.structures.length; index += 1) {
    total += structureDefense(realm.structures[index]);
  }
  return total;
}

function kingdomScore(realm) {
  let base = 0;
  for (let index = 0; index < realm.structures.length; index += 1) {
    base += structureScore(realm.structures[index]);
  }
  const total = base + 15 * realm.wins - 10 * realm.losses;
  return total > 0 ? total : 0;
}

function clamp(value, low, high) {
  if (value < low) {
    return low;
  }
  if (value > high) {
    return high;
  }
  return value;
}

function buildCost(kind) {
  return [COST_GOLD[kind], COST_WOOD[kind], COST_STONE[kind]];
}

function upgradeCost(kind, level) {
  const gold = (Math.floor(COST_GOLD[kind] / 2) + 20) * level;
  const wood = (Math.floor(COST_WOOD[kind] / 2) + 10) * level;
  const stone = (Math.floor(COST_STONE[kind] / 2) + 10) * level;
  return [gold, wood, stone];
}

function factionHash(name) {
  let total = 0;
  for (let index = 0; index < name.length; index += 1) {
    total += (index + 1) * name.charCodeAt(index);
  }
  return total;
}

function allyCount(treaties) {
  let total = 0;
  const keys = Object.keys(treaties);
  for (let index = 0; index < keys.length; index += 1) {
    if (treaties[keys[index]] === STANCE_ALLY) {
      total += 1;
    }
  }
  return total;
}

function cloneKingdom(source) {
  const structures = [];
  for (let index = 0; index < source.structures.length; index += 1) {
    const item = source.structures[index];
    structures.push({ sid: item.sid, kind: item.kind, level: item.level });
  }
  const treaties = {};
  const keys = Object.keys(source.treaties);
  for (let index = 0; index < keys.length; index += 1) {
    treaties[keys[index]] = source.treaties[keys[index]];
  }
  return {
    initialized: source.initialized,
    turn: source.turn,
    gold: source.gold,
    food: source.food,
    wood: source.wood,
    stone: source.stone,
    pop: source.pop,
    army: source.army,
    nextId: source.nextId,
    wins: source.wins,
    losses: source.losses,
    famines: source.famines,
    structures,
    treaties,
  };
}

function kindName(kind) {
  return STRUCTURE_TYPES[kind];
}

function stanceName(value) {
  return STANCE_NAMES[value] === undefined ? "neutral" : STANCE_NAMES[value];
}

function treatySize(treaties) {
  return Object.keys(treaties).length;
}

module.exports = {
  STRUCTURE_TYPES,
  STRUCTURE_INDEX,
  COST_GOLD,
  COST_WOOD,
  COST_STONE,
  SCORE_PER_LEVEL,
  DEFENSE_PER_LEVEL,
  STANCE_NAMES,
  STANCE_INDEX,
  STANCE_NEUTRAL,
  STANCE_ALLY,
  MAX_LEVEL,
  MAX_STRUCTURES,
  MAX_TREATIES,
  MAX_TURNS,
  MAX_POP,
  MAX_ARMY,
  RESOURCE_CAP,
  JOURNAL_LIMIT,
  createKingdom,
  structureScore,
  structureDefense,
  kingdomDefense,
  kingdomScore,
  clamp,
  buildCost,
  upgradeCost,
  factionHash,
  allyCount,
  cloneKingdom,
  kindName,
  stanceName,
  treatySize,
};
