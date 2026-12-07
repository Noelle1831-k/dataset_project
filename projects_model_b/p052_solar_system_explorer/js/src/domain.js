'use strict';

const BODIES = {
  MERCURY: { dist: 10, base: 12 }, VENUS: { dist: 20, base: 18 },
  EARTH: { dist: 30, base: 20 }, MOON: { dist: 35, base: 15 },
  MARS: { dist: 45, base: 25 }, JUPITER: { dist: 70, base: 40 },
  IO: { dist: 75, base: 30 }, EUROPA: { dist: 78, base: 35 },
  SATURN: { dist: 95, base: 45 }, TITAN: { dist: 100, base: 38 },
  URANUS: { dist: 120, base: 50 }, NEPTUNE: { dist: 145, base: 55 },
};
const MODES = { ORBIT: 5000, LAND: 10000, DEEP: 15000 };
const UPGRADE_COSTS = { FUEL: 100, HULL: 80, LAB: 150 };

function createMission(mid, at, fuel, hull, credits) {
  return {
    mid, at, fuel, fuelMax: Math.max(fuel, 40), hull, hullMax: 100,
    credits, lab: 0, science: 0, scans: 0, alerts: 0,
  };
}

function cloneMission(mission) {
  return { ...mission };
}

function routeCost(origin, target) {
  const delta = Math.abs(BODIES[origin].dist - BODIES[target].dist);
  return Math.max(2, Math.floor(delta / 3));
}

function scanGain(body, mode, lab) {
  const baseGain = Math.floor((BODIES[body].base * MODES[mode]) / 10000);
  return baseGain + Math.floor((baseGain * lab * 10) / 100);
}

function deepDamage(body) {
  return Math.floor(BODIES[body].base / 20);
}

module.exports = {
  BODIES, MODES, UPGRADE_COSTS, createMission, cloneMission, routeCost, scanGain, deepDamage,
};
