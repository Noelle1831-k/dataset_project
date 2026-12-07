"use strict";

const { Fault, intIn, requireKeys } = require("./lexer");
const { buildCar, buildResult, applyResult, snapshotCar, SPEED_MIN, SPEED_MAX, GRIP_MIN, GRIP_MAX } = require("./domain");

function assess(car) {
  if (car.damage >= 100) {
    return "retired";
  }
  if (car.damage >= 70) {
    return "critical";
  }
  if (car.speed >= 360) {
    return "overspeed";
  }
  if (car.grip <= 20) {
    return "unstable";
  }
  return "clear";
}

function createOperationEngine(repository, journal) {
  function register(args) {
    requireKeys(args, ["car", "speed", "accel", "grip"]);
    const car = buildCar(args);
    if (repository.find(car.carId) !== undefined) {
      throw new Fault("DUP");
    }
    repository.register(car);
    journal.record("REGISTER", car.carId, null, 0);
    return ["OK REGISTER car=" + car.carId];
  }

  function tune(args) {
    requireKeys(args, ["car"], ["speed", "grip", "repair"]);
    const car = repository.get(args.car);
    if (!Object.hasOwn(args, "speed") && !Object.hasOwn(args, "grip")
        && !Object.hasOwn(args, "repair")) {
      throw new Fault("ARG");
    }
    const old = snapshotCar(car);
    const dspeed = Object.hasOwn(args, "speed") ? intIn(args.speed, -40, 40) : 0;
    const dgrip = Object.hasOwn(args, "grip") ? intIn(args.grip, -40, 40) : 0;
    const repair = Object.hasOwn(args, "repair") ? intIn(args.repair, 0, 40) : 0;
    const newSpeed = car.speed + dspeed;
    const newGrip = car.grip + dgrip;
    if (newSpeed < SPEED_MIN || newSpeed > SPEED_MAX) {
      throw new Fault("RANGE");
    }
    if (newGrip < GRIP_MIN || newGrip > GRIP_MAX) {
      throw new Fault("RANGE");
    }
    if (dspeed === 0 && dgrip === 0 && repair === 0) {
      throw new Fault("NOOP");
    }
    car.speed = newSpeed;
    car.grip = newGrip;
    car.damage = Math.max(0, car.damage - repair);
    car.tune += 1;
    journal.record("TUNE", car.carId, old, repository.resultCount());
    return ["OK TUNE car=" + car.carId + " speed=" + car.speed + " grip=" + car.grip
      + " damage=" + car.damage + " tune=" + car.tune + " alert=" + assess(car)];
  }

  function race(args) {
    requireKeys(args, ["car", "track", "mode"]);
    const car = repository.get(args.car);
    const simulated = buildResult(car, args.track, args.mode);
    if (repository.resultCount() >= 256) {
      throw new Fault("LIMIT");
    }
    const old = snapshotCar(car);
    applyResult(car, simulated.result, simulated.newDamage);
    const before = repository.resultCount();
    repository.appendResult(simulated.result);
    journal.record("RACE", car.carId, old, before);
    const result = simulated.result;
    return ["OK RACE car=" + car.carId + " track=" + result.track + " mode=" + result.mode
      + " points=" + result.points + " ticks=" + result.ticks + " damage=" + result.damage
      + " total=" + car.points + " status=" + result.status + " alert=" + assess(car)];
  }

  return { register, tune, race };
}

module.exports = { assess, createOperationEngine };
