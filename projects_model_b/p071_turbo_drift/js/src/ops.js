"use strict";
const { LexError, decodeInt, decodeText, requireKeys } = require("./lexer");
const { buildCar, applyTune, recordRun, driftScore } = require("./domain");
class OperationError extends Error {
  constructor(code, detail = null) { super(code); this.code = code; this.detail = detail; }
}
function createEngine(registry, journal) {
  function register(fields) {
    requireKeys(fields, ["car", "name", "power", "grip", "weight"]);
    let car;
    try { car = buildCar(fields); } catch (error) { throw new OperationError(error.code); }
    if (registry.has(car.carId)) throw new OperationError("DUPLICATE", car.carId);
    journal.capture();
    if (registry.add(car) === null) throw new OperationError("BAD_ARG");
    return { car: car.carId, name: car.name };
  }
  function tune(fields) {
    requireKeys(fields, ["car", "power", "grip"]);
    let carId, powerDelta, gripDelta;
    try {
      carId = decodeText(fields.car);
      powerDelta = decodeInt(fields.power);
      gripDelta = decodeInt(fields.grip);
    } catch (error) { throw new OperationError(error.code); }
    if (powerDelta < -40 || powerDelta > 40 || gripDelta < -40 || gripDelta > 40) {
      throw new OperationError("BAD_ARG");
    }
    const car = registry.get(carId);
    if (!car) throw new OperationError("NOT_FOUND", carId);
    journal.capture();
    applyTune(car, powerDelta, gripDelta);
    return { car: carId, power: car.power, grip: car.grip };
  }
  function run(fields) {
    requireKeys(fields, ["car", "angle", "combo", "speed"]);
    let carId, angle, combo, speed;
    try {
      carId = decodeText(fields.car);
      angle = decodeInt(fields.angle);
      combo = decodeInt(fields.combo);
      speed = decodeInt(fields.speed);
    } catch (error) { throw new OperationError(error.code); }
    if (angle < 0 || angle > 90 || combo < 0 || combo > 10 || speed < 0 || speed > 200) {
      throw new OperationError("BAD_ARG");
    }
    const car = registry.get(carId);
    if (!car) throw new OperationError("NOT_FOUND", carId);
    journal.capture();
    const score = driftScore(car.power, car.grip, car.weight, angle, combo, speed);
    recordRun(car, score);
    registry.noteRun();
    return { car: carId, score, best: car.best, runs: car.runs };
  }
  function rollback(steps) { return journal.rollback(steps); }
  return { register, tune, run, rollback };
}
module.exports = { OperationError, createEngine };
