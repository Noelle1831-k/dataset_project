"use strict";

const ASSETS = ["farm", "barracks", "market", "wall"];
const MAX_LEVEL = 12;
const MAX_TROOPS = 50000;
const MIN_MARCH = 100;
const MAX_TERRITORY = 99;

function zeroAssets() {
  return { farm: 0, barracks: 0, market: 0, wall: 0 };
}

function auditKingdom(kingdom) {
  if (kingdom.gold < 0 || kingdom.grain < 0 || kingdom.troops < 0) {
    return false;
  }
  if (kingdom.troops > MAX_TROOPS) {
    return false;
  }
  for (const asset of ASSETS) {
    const level = kingdom.assets[asset];
    if (!Number.isInteger(level) || level < 0 || level > MAX_LEVEL) {
      return false;
    }
  }
  return true;
}

function makeKingdom(kid, house, gold, grain) {
  const kingdom = {
    kid,
    house,
    gold,
    grain,
    troops: 0,
    assets: zeroAssets(),
    held: new Set(),
    status: "active",
  };
  if (!auditKingdom(kingdom)) {
    throw new Error("invariant");
  }
  return kingdom;
}

function scoreOf(kingdom) {
  let build = 0;
  for (const asset of ASSETS) {
    build += kingdom.assets[asset];
  }
  return kingdom.gold + kingdom.grain + kingdom.troops * 3 +
    build * 50 + kingdom.held.size * 120;
}

function holdingsOf(kingdom) {
  return kingdom.held.size;
}

function cloneKingdom(kingdom) {
  const assets = zeroAssets();
  for (const asset of ASSETS) {
    assets[asset] = kingdom.assets[asset];
  }
  return {
    kid: kingdom.kid,
    house: kingdom.house,
    gold: kingdom.gold,
    grain: kingdom.grain,
    troops: kingdom.troops,
    assets,
    held: new Set(kingdom.held),
    status: kingdom.status,
  };
}

function developCost(level) {
  return (level + 1) * 40;
}

function recruitCost(troops) {
  return { gold: troops * 3, grain: troops * 2 };
}

function marchPower(sent, barracks, wall) {
  return sent * 4 + barracks * 30 + wall * 20;
}

function garrisonFor(index) {
  return 300 + 25 * index;
}

function parseTerritory(text) {
  if (text.length < 2 || (text[0] !== "T" && text[0] !== "t")) {
    throw new Error("territory");
  }
  const body = text.slice(1);
  if (!/^[0-9]+$/.test(body) || (body.length > 1 && body[0] === "0")) {
    throw new Error("territory");
  }
  const index = Number(body);
  if (!Number.isSafeInteger(index) || index < 1 || index > MAX_TERRITORY) {
    throw new Error("territory");
  }
  return { index, territory: "T" + index };
}

function assetIndex(name) {
  const slot = ASSETS.indexOf(name);
  if (slot < 0) {
    throw new Error("asset");
  }
  return slot;
}

module.exports = {
  ASSETS,
  MAX_LEVEL,
  MAX_TROOPS,
  MIN_MARCH,
  MAX_TERRITORY,
  makeKingdom,
  scoreOf,
  holdingsOf,
  cloneKingdom,
  developCost,
  recruitCost,
  marchPower,
  garrisonFor,
  parseTerritory,
  assetIndex,
};
