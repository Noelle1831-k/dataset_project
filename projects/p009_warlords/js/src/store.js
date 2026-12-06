"use strict";

const MAX_PROVINCES = 256;
const CAPACITY = { plains: 5000, hills: 4000, forest: 4500, capital: 8000 };
const DEFENSE = { plains: 20, forest: 80, hills: 120, capital: 200 };
const ATTACK = { plains: 30, forest: 10, hills: 5, capital: 40 };
const SCORE_BONUS = { plains: 0, forest: 25, hills: 50, capital: 100 };

function newWorld() {
  return { provinces: [] };
}

function clearWorld(world) {
  world.provinces = [];
}

function copyWorld(world) {
  const provinces = [];
  for (let i = 0; i < world.provinces.length; i += 1) {
    const province = world.provinces[i];
    provinces.push({
      id: province.id,
      name: province.name,
      owner: province.owner,
      terrain: province.terrain,
      troops: province.troops,
      gold: province.gold,
    });
  }
  return { provinces: provinces };
}

function findIndex(world, provinceId) {
  const provinces = world.provinces;
  for (let index = 0; index < provinces.length; index += 1) {
    if (provinces[index].id === provinceId) {
      return index;
    }
  }
  return -1;
}

function getProvince(world, provinceId) {
  const index = findIndex(world, provinceId);
  if (index < 0) {
    return undefined;
  }
  return world.provinces[index];
}

function provinceCount(world) {
  return world.provinces.length;
}

function addRecord(world, provinceId, name, owner, terrain, troops, gold) {
  const province = {
    id: provinceId,
    name: name,
    owner: owner,
    terrain: terrain,
    troops: troops,
    gold: gold,
  };
  world.provinces.push(province);
  return province;
}

function terrainCapacity(terrain) {
  return CAPACITY[terrain];
}

function terrainDefense(terrain) {
  return DEFENSE[terrain];
}

function terrainAttack(terrain) {
  return ATTACK[terrain];
}

function scoreBonus(terrain) {
  return SCORE_BONUS[terrain];
}

module.exports = {
  MAX_PROVINCES,
  CAPACITY,
  DEFENSE,
  ATTACK,
  SCORE_BONUS,
  newWorld,
  clearWorld,
  copyWorld,
  findIndex,
  getProvince,
  provinceCount,
  addRecord,
  terrainCapacity,
  terrainDefense,
  terrainAttack,
  scoreBonus,
};
