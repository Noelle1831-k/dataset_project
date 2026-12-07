"use strict";

const domain = require("./domain");
const { createJournal } = require("./journal");
const { createRegistry } = require("./registry");

function createOperationEngine() {
  let race = domain.createRace();
  const registry = createRegistry();
  const journal = createJournal();

  function initRace(track, laps) {
    race = domain.createRace();
    race.initialized = true;
    race.track = track;
    race.laps = laps;
    registry.reset();
    journal.clear();
    return `OK INIT track=${track} laps=${laps}`;
  }

  function register(carId, name, power, grip) {
    if (!race.initialized) {
      return "ERR NOT_INIT";
    }
    if (registry.has(carId)) {
      return "ERR DUPLICATE_CAR";
    }
    if (registry.count() >= domain.MAX_CARS) {
      return "ERR GRID_FULL";
    }
    const car = domain.createCar(carId, name, power, grip);
    journal.record(race, registry);
    registry.add(car);
    return `OK REGISTER car=${carId}`;
  }

  function grid(carId, lane) {
    if (!race.initialized) {
      return "ERR NOT_INIT";
    }
    const car = registry.resolve(carId);
    if (!car) {
      return "ERR NOT_REGISTERED";
    }
    if (car.gridded) {
      return "ERR ALREADY_GRIDDED";
    }
    journal.record(race, registry);
    car.gridded = true;
    car.lane = lane;
    return `OK GRID car=${carId} lane=${lane}`;
  }

  function step(ticks) {
    if (!race.initialized) {
      return "ERR NOT_INIT";
    }
    if (registry.count() === 0) {
      return "ERR NO_CARS";
    }
    if (registry.griddedCount() !== registry.count()) {
      return "ERR NOT_READY";
    }
    if (registry.finishedCount() === registry.count()) {
      return "ERR RACE_OVER";
    }
    journal.record(race, registry);
    for (let elapsed = 0; elapsed < ticks; elapsed += 1) {
      race.tick += 1;
      for (const car of registry.allCars()) {
        if (domain.applyTick(car, race.tick, race.laps)) {
          race.finishCount += 1;
          car.finishSeq = race.finishCount;
        }
      }
    }
    return `OK STEP n=${ticks} tick=${race.tick} finished=${registry.finishedCount()}`;
  }

  function attack(attackerId, targetId) {
    if (!race.initialized) {
      return "ERR NOT_INIT";
    }
    const attacker = registry.resolve(attackerId);
    const target = registry.resolve(targetId);
    if (!attacker || !target) {
      return "ERR NOT_REGISTERED";
    }
    if (attackerId === targetId || !attacker.gridded) {
      return "ERR BAD_TARGET";
    }
    const failure = domain.attackReady(attacker, target);
    if (failure) {
      return `ERR ${failure}`;
    }
    const gap = target.dist - attacker.dist;
    journal.record(race, registry);
    attacker.energy -= 15;
    attacker.dist += 250;
    target.dist = Math.max(0, target.dist - 150);
    const line = race.laps * domain.TRACK_LEN;
    if (attacker.dist >= line && attacker.status === domain.STATUS_ACTIVE) {
      attacker.dist = line;
      attacker.status = domain.STATUS_FINISHED;
      attacker.finishTick = race.tick;
      race.finishCount += 1;
      attacker.finishSeq = race.finishCount;
    }
    return `OK ATTACK car=${attackerId} target=${targetId} gap=${gap} energy=${attacker.energy}`;
  }

  function undo(steps) {
    const result = journal.undo(steps, race, registry);
    if (result.error) {
      return `ERR ${result.error}`;
    }
    race = result.race;
    return `OK UNDO n=${steps} tick=${race.tick} cars=${registry.count()}`;
  }

  return {
    initRace, register, grid, step, attack, undo,
    registry,
    journal,
    getRace: () => race,
  };
}

module.exports = { createOperationEngine };
