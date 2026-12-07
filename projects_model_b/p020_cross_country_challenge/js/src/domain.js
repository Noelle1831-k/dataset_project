"use strict";

const CLASSES = ["buggy", "truck", "rally"];
const STAGES = ["gravel", "mud", "rock", "sand", "snow"];

const TERRAIN = {
  gravel: { power: 10000, grip: 9000 },
  mud: { power: 8500, grip: 7000 },
  rock: { power: 9000, grip: 7500 },
  sand: { power: 9500, grip: 6500 },
  snow: { power: 8000, grip: 6000 },
};

const CLASS_MODS = {
  buggy: { power: 0, grip: 8 },
  truck: { power: 6, grip: 0 },
  rally: { power: 3, grip: 3 },
};

const MAX_RIGS = 200;
const MAX_RESULTS = 800;
const FRAGILE_LIMIT = 40;
const FRAGILE_PENALTY = 50;

function clampAttr(value) {
  // Keep every tuned attribute inside the 0..100 performance band.
  if (value < 0) {
    return 0;
  }
  if (value > 100) {
    return 100;
  }
  return value;
}

function buildVehicle(vid, cls, power, grip, durability) {
  // Validate class membership and attribute ranges before construction.
  if (!CLASSES.includes(cls)) {
    return { vehicle: null, error: "ERR ARG" };
  }
  const stats = [power, grip, durability];
  for (let i = 0; i < stats.length; i += 1) {
    if (stats[i] < 0 || stats[i] > 100) {
      return { vehicle: null, error: "ERR ARG" };
    }
  }
  return { vehicle: { vid, cls, power, grip, durability }, error: null };
}

function effectiveStats(vehicle, stage) {
  // Terrain basis points applied to class-adjusted raw attributes.
  const terrain = TERRAIN[stage];
  const mods = CLASS_MODS[vehicle.cls];
  const rawPower = clampAttr(vehicle.power + mods.power);
  const rawGrip = clampAttr(vehicle.grip + mods.grip);
  return {
    power: Math.floor((rawPower * terrain.power) / 10000),
    grip: Math.floor((rawGrip * terrain.grip) / 10000),
  };
}

function raceTime(vehicle, stage) {
  // Lower is faster; fragile chassis pay a flat penalty.
  if (!TERRAIN[stage]) {
    return null;
  }
  const eff = effectiveStats(vehicle, stage);
  const score = 2 * eff.power + eff.grip + Math.floor(vehicle.durability / 5);
  let total = Math.floor(1000000 / (score + 100)) + 100;
  if (vehicle.durability < FRAGILE_LIMIT) {
    total += FRAGILE_PENALTY;
  }
  return total;
}

function renderVehicle(vehicle) {
  // Canonical STATE header line.
  return `VEHICLE vid=${vehicle.vid} class=${vehicle.cls} power=${vehicle.power} grip=${vehicle.grip} durability=${vehicle.durability}`;
}

module.exports = {
  CLASSES,
  STAGES,
  TERRAIN,
  CLASS_MODS,
  MAX_RIGS,
  MAX_RESULTS,
  clampAttr,
  buildVehicle,
  effectiveStats,
  raceTime,
  renderVehicle,
};
