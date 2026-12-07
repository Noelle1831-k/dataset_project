"use strict";

const TERRAINS = ["plains", "hills", "forest", "fortress"];
const BONUS = {
  plains: [3, 1],
  hills: [1, 3],
  forest: [2, 2],
  fortress: [0, 5],
};
const NEUTRAL = "none";
const STATUS_NEUTRAL = "neutral";
const STATUS_HELD = "held";

function createProvince(index) {
  return {
    pid: `P${index}`,
    index,
    terrain: TERRAINS[(index - 1) % TERRAINS.length],
    owner: NEUTRAL,
    garrison: 6 + (index % 4) * 2,
    value: 5 + (index * 3) % 9,
  };
}

function terrainBonus(terrain, defense) {
  const pair = BONUS[terrain] || [0, 0];
  return defense ? pair[1] : pair[0];
}

function provinceStatus(province) {
  return province.owner === NEUTRAL ? STATUS_NEUTRAL : STATUS_HELD;
}

function validIdentifier(value) {
  return typeof value === "string" && value.length >= 1 && value.length <= 12 && /^[A-Za-z0-9_]+$/.test(value);
}

function attackPower(army, province) {
  return army.strength * 2 + terrainBonus(province.terrain, false);
}

function defensePower(province) {
  return province.garrison * 2 + terrainBonus(province.terrain, true);
}

module.exports = {
  TERRAINS, NEUTRAL, STATUS_NEUTRAL, STATUS_HELD,
  createProvince, terrainBonus, provinceStatus, validIdentifier, attackPower, defensePower,
};
