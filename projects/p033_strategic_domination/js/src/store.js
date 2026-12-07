"use strict";

const MAX_PROV = 200;
const MAX_HISTORY = 100;
const TERRAINS = ["PLAIN", "HILL", "FOREST"];
const ATK = [100, 110, 80];
const DEF = [100, 130, 120];

function provinceScore(province) {
  const bonus = province.owner === "P" ? 30 : 0;
  return 20 * province.value + 3 * province.garrison + 4 * province.fort + bonus;
}

function ownerName(token) {
  const upper = token.toUpperCase();
  if (upper === "P" || upper === "PLAYER") {
    return "P";
  }
  if (upper === "E" || upper === "ENEMY") {
    return "E";
  }
  return null;
}

function terrainIndex(token) {
  const upper = token.toUpperCase();
  const found = TERRAINS.indexOf(upper);
  return found >= 0 ? found : null;
}

function makeProvince(pid) {
  const owner = pid === 1 ? "P" : "E";
  const garrison = pid === 1 ? 10 : 4 + (pid * 7) % 9;
  return {
    pid,
    owner,
    terrain: (pid - 1) % 3,
    garrison,
    fort: 0,
    value: 3 + (pid * 5) % 7,
  };
}

function newGame(n) {
  const provinces = [];
  for (let pid = 1; pid <= n; pid += 1) {
    provinces.push(makeProvince(pid));
  }
  return { n, gold: 800, manpower: 400, turns: 0, provinces };
}

function validId(state, pid) {
  return pid >= 1 && pid <= state.n;
}

function getProvince(state, pid) {
  if (!validId(state, pid)) {
    return null;
  }
  return state.provinces[pid - 1];
}

module.exports = {
  MAX_PROV,
  MAX_HISTORY,
  TERRAINS,
  ATK,
  DEF,
  provinceScore,
  ownerName,
  terrainIndex,
  makeProvince,
  newGame,
  validId,
  getProvince,
};
