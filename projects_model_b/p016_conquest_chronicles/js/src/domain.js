"use strict";

const TERRAINS = ["plains", "forest", "hills", "coast"];
const TERRAIN_MULTIPLIER = {
  plains: 1000, forest: 1200, hills: 1400, coast: 1100,
};
const LIMITS = {
  idMin: 1, idMax: 99999, garrisonMax: 1000000,
  resourceMax: 1000000, techMax: 5000, ownerMax: 2,
  troopMin: 1, troopMax: 200000,
};

class DomainError extends Error {
  constructor(code) {
    super(code);
    this.code = code;
  }
}

function decodeTerrain(token) {
  const terrain = token.toLowerCase();
  if (!TERRAINS.includes(terrain)) {
    throw new DomainError("ARG");
  }
  return terrain;
}

function buildProvince(pid, terrain, garrison, resource, tech, owner) {
  if (pid < LIMITS.idMin || pid > LIMITS.idMax ||
      garrison < 0 || garrison > LIMITS.garrisonMax ||
      resource < 0 || resource > LIMITS.resourceMax ||
      tech < 0 || tech > LIMITS.techMax ||
      owner < 0 || owner > LIMITS.ownerMax) {
    throw new DomainError("RANGE");
  }
  return { pid, terrain: decodeTerrain(terrain), owner,
    garrison, resource, tech };
}

function terrainMultiplier(terrain) {
  return TERRAIN_MULTIPLIER[terrain];
}

function scoreProvince(province) {
  return province.garrison * 3 + province.resource * 2 + province.tech * 5;
}

function cloneProvince(province) {
  return { pid: province.pid, terrain: province.terrain,
    owner: province.owner, garrison: province.garrison,
    resource: province.resource, tech: province.tech };
}

function ensureTroops(troops) {
  if (troops < LIMITS.troopMin || troops > LIMITS.troopMax) {
    throw new DomainError("RANGE");
  }
}

module.exports = { TERRAINS, LIMITS, DomainError, decodeTerrain,
  buildProvince, terrainMultiplier, scoreProvince, cloneProvince,
  ensureTroops };
