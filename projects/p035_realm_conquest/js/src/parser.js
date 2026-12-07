const TERRAINS = ["plain", "forest", "hill"];
const FACTORS = [1, 2, 3];

function parseIntStrict(token) {
  if (!token || !/^[+-]?[0-9]+$/.test(token)) {
    return null;
  }
  const value = Number(token);
  if (!Number.isSafeInteger(value) || Math.abs(value) > 1000000000) {
    return null;
  }
  return value;
}

function parseTerrain(token) {
  return TERRAINS.indexOf(token);
}

function terrainName(index) {
  if (index >= 0 && index < TERRAINS.length) {
    return TERRAINS[index];
  }
  return "plain";
}

function terrainFactor(index) {
  if (index >= 0 && index < FACTORS.length) {
    return FACTORS[index];
  }
  return 1;
}

function parseOwner(token) {
  const value = parseIntStrict(token);
  if (value === null || value < 0 || value > 2) {
    return -1;
  }
  return value;
}

function validName(name) {
  if (!name || name.length > 20) {
    return false;
  }
  for (let i = 0; i < name.length; i += 1) {
    const code = name[i];
    if (!/[A-Za-z0-9_-]/.test(code)) {
      return false;
    }
  }
  return true;
}

module.exports = { parseIntStrict, parseTerrain, terrainName, terrainFactor, parseOwner, validName };
