const TERRAINS = ["PLAIN", "HILL", "FOREST", "MOUNTAIN", "FORT"];
const TERRAIN_MUL = { PLAIN: 100, HILL: 130, FOREST: 115, MOUNTAIN: 160, FORT: 200 };
const TERRAIN_COST = { PLAIN: 1, HILL: 3, FOREST: 2, MOUNTAIN: 5, FORT: 2 };
const UNIT_MUL = { INFANTRY: 100, CAVALRY: 125, ARCHER: 110 };

function tokenize(line) {
  const trimmed = line.trim();
  if (trimmed.length === 0) {
    return [];
  }
  return trimmed.split(/\s+/);
}

function parseInteger(tok) {
  if (tok === undefined || tok === null) {
    return { ok: false, value: 0 };
  }
  const s = String(tok);
  if (s.length === 0) {
    return { ok: false, value: 0 };
  }
  let neg = false;
  let i = 0;
  if (s[0] === "-") {
    neg = true;
    i = 1;
  } else if (s[0] === "+") {
    i = 1;
  }
  if (i >= s.length) {
    return { ok: false, value: 0 };
  }
  let total = 0;
  while (i < s.length) {
    const ch = s[i];
    if (ch < "0" || ch > "9") {
      return { ok: false, value: 0 };
    }
    total = total * 10 + (ch.charCodeAt(0) - 48);
    i += 1;
  }
  if (neg) {
    total = -total;
  }
  return { ok: true, value: total };
}

function parseNonNeg(tok) {
  const res = parseInteger(tok);
  if (!res.ok || res.value < 0) {
    return { ok: false, value: 0 };
  }
  return res;
}

function terrainMul(name) {
  if (Object.prototype.hasOwnProperty.call(TERRAIN_MUL, name)) {
    return TERRAIN_MUL[name];
  }
  return -1;
}

function terrainCost(name) {
  if (Object.prototype.hasOwnProperty.call(TERRAIN_COST, name)) {
    return TERRAIN_COST[name];
  }
  return -1;
}

function unitMul(name) {
  if (Object.prototype.hasOwnProperty.call(UNIT_MUL, name)) {
    return UNIT_MUL[name];
  }
  return -1;
}

function isTerrain(name) {
  return terrainMul(name) >= 0;
}

function isUnit(name) {
  return unitMul(name) >= 0;
}

module.exports = {
  TERRAINS,
  TERRAIN_MUL,
  TERRAIN_COST,
  UNIT_MUL,
  tokenize,
  parseInteger,
  parseNonNeg,
  terrainMul,
  terrainCost,
  unitMul,
  isTerrain,
  isUnit,
};
