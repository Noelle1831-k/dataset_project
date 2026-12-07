"use strict";

const STATUS_ACTIVE = "ACTIVE";
const STATUS_DOWNED = "DOWNED";
const STATUS_EXTRACTED = "EXTRACTED";

const SAFE_DISTANCE = 240;
const HEALTH_CAP = 100;
const STAMINA_CAP = 64;
const SUPPLY_CAP = 999;

const CLASS_PROFILE = {
  TRACEUR: { pace: 2, evade: 3, weapon: 0, supply: 0 },
  GUNNER: { pace: 0, evade: 1, weapon: 3, supply: 0 },
  MEDIC: { pace: 1, evade: 2, weapon: 1, supply: 0 },
  SCAV: { pace: 1, evade: 2, weapon: 0, supply: 2 },
};

function profileOf(runner) {
  return CLASS_PROFILE[runner.archetype];
}

function scoreOf(runner) {
  let total = runner.distance * 2 + runner.kills * 25 + runner.supplies * 3 + runner.health;
  if (runner.status === STATUS_EXTRACTED) {
    total += 300;
  } else if (runner.status === STATUS_DOWNED) {
    total = Math.floor(total / 2);
  }
  return total;
}

function refreshRunner(runner) {
  if (runner.health <= 0) {
    runner.health = 0;
    runner.stamina = 0;
    runner.status = STATUS_DOWNED;
  } else if (runner.distance >= SAFE_DISTANCE) {
    runner.status = STATUS_EXTRACTED;
  } else {
    runner.status = STATUS_ACTIVE;
  }
  runner.score = scoreOf(runner);
  return runner;
}

function createRunner(rid, archetype, pace, health) {
  const profile = CLASS_PROFILE[archetype];
  const runner = {
    rid,
    archetype,
    pace,
    health,
    stamina: Math.min(STAMINA_CAP, 24 + pace * 2),
    supplies: 4 + profile.supply,
    distance: 0,
    kills: 0,
    status: STATUS_ACTIVE,
    score: 0,
  };
  return refreshRunner(runner);
}

function cloneRunner(runner) {
  return Object.assign({}, runner);
}

function isActive(runner) {
  return runner.status === STATUS_ACTIVE;
}

module.exports = {
  STATUS_ACTIVE, STATUS_DOWNED, STATUS_EXTRACTED, SAFE_DISTANCE, HEALTH_CAP,
  STAMINA_CAP, SUPPLY_CAP, CLASS_PROFILE, profileOf, scoreOf, refreshRunner,
  createRunner, cloneRunner, isActive,
};
