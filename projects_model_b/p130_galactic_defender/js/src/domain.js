"use strict";

const ACTIVE = "ACTIVE";
const DOWN = "DOWN";
const OPEN = "OPEN";
const CLEARED = "CLEARED";
const MIN_SHIP = 1;
const MAX_SHIP = 5;
const MAX_THREAT = 300;

function pilotHull(ship) {
  return 120 + 30 * ship;
}

function sectorIntegrity(threat) {
  return 100 + 3 * threat;
}

function sectorReward(threat) {
  return 40 + 2 * threat;
}

function createPilot(ident, ship) {
  if (!Number.isInteger(ship) || ship < MIN_SHIP || ship > MAX_SHIP) {
    throw new RangeError("ship");
  }
  const hull = pilotHull(ship);
  return {
    ident, ship, hull, maxHull: hull, status: ACTIVE,
    kills: 0, score: 0, shots: 0,
  };
}

function createSector(ident, threat) {
  if (!Number.isInteger(threat) || threat < 0 || threat > MAX_THREAT) {
    throw new RangeError("threat");
  }
  const integrity = sectorIntegrity(threat);
  return {
    ident, threat, integrity, maxIntegrity: integrity,
    reward: sectorReward(threat), status: OPEN, visits: 0, damage: 0,
  };
}

function attackPower(ship, weapon) {
  return 25 + 8 * ship + 12 * weapon;
}

function sectorDamage(power, threat) {
  return Math.max(5, power - Math.floor(threat / 10));
}

function counterDamage(threat, ship) {
  return Math.max(2, Math.floor(threat / 15) - 2 * ship);
}

function isDown(pilot) {
  return pilot.status === DOWN || pilot.hull <= 0;
}

function applyCounter(pilot, amount) {
  pilot.hull = Math.max(0, pilot.hull - amount);
  if (pilot.hull === 0) pilot.status = DOWN;
}

module.exports = {
  ACTIVE, DOWN, OPEN, CLEARED, MIN_SHIP, MAX_SHIP, MAX_THREAT,
  pilotHull, sectorIntegrity, sectorReward, createPilot, createSector,
  attackPower, sectorDamage, counterDamage, isDown, applyCounter,
};
