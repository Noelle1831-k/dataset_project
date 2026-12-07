"use strict";

const TERRAIN = Object.freeze({
  PLAINS: [2, 1],
  FOREST: [0, 3],
  HILLS: [1, 4],
  COAST: [3, 0],
});
const SECTORS = Object.freeze(["farm", "mine", "barracks", "walls"]);
const ACTIVE = "ACTIVE";
const FALLEN = "FALLEN";
const WORD_PATTERN = /^[\p{L}\p{N}_-]+$/u;

function validWord(value) {
  if (typeof value !== "string" || value.length === 0) {
    return false;
  }
  if (Array.from(value).length > 31) {
    return false;
  }
  return WORD_PATTERN.test(value);
}

function makeKingdom(kid, name, terrain, grain, gold, troops) {
  if (!validWord(kid) || !validWord(name)) {
    return null;
  }
  if (!Object.prototype.hasOwnProperty.call(TERRAIN, terrain)) {
    return null;
  }
  if (Math.min(grain, gold, troops) < 0 || troops === 0) {
    return null;
  }
  return {
    kid,
    name,
    terrain,
    farm: 1,
    mine: 1,
    barracks: 1,
    walls: 1,
    grain,
    gold,
    troops,
    morale: 60,
    wins: 0,
    losses: 0,
    status: ACTIVE,
  };
}

function score(kingdom) {
  const levels = kingdom.farm + kingdom.mine + kingdom.barracks + kingdom.walls;
  return (
    Math.floor(kingdom.grain / 10) +
    Math.floor(kingdom.gold / 5) +
    kingdom.troops * 2 +
    levels * 15 +
    kingdom.wins * 40 -
    kingdom.losses * 15 +
    Math.floor(kingdom.morale / 2)
  );
}

function snapshot(kingdom) {
  return {
    kid: kingdom.kid,
    name: kingdom.name,
    terrain: kingdom.terrain,
    farm: kingdom.farm,
    mine: kingdom.mine,
    barracks: kingdom.barracks,
    walls: kingdom.walls,
    grain: kingdom.grain,
    gold: kingdom.gold,
    troops: kingdom.troops,
    morale: kingdom.morale,
    wins: kingdom.wins,
    losses: kingdom.losses,
    status: kingdom.status,
  };
}

function restore(record) {
  return {
    kid: record.kid,
    name: record.name,
    terrain: record.terrain,
    farm: record.farm,
    mine: record.mine,
    barracks: record.barracks,
    walls: record.walls,
    grain: record.grain,
    gold: record.gold,
    troops: record.troops,
    morale: record.morale,
    wins: record.wins,
    losses: record.losses,
    status: record.status,
  };
}

module.exports = {
  TERRAIN,
  SECTORS,
  ACTIVE,
  FALLEN,
  validWord,
  makeKingdom,
  score,
  snapshot,
  restore,
};
