"use strict";

const domain = require("./domain");
const { ERR, parseIntBounded, isValidId, checkArity } = require("./lexer");

const MAX_DELTA = 50;

function createEngine(repo, journal) {
  // Stateful mutation layer: every success journals a pre-image first.
  function register(line) {
    const arity = checkArity(line, 5);
    if (arity !== null) {
      return [arity];
    }
    const vid = line.args[0];
    const cls = line.args[1].toLowerCase();
    if (!isValidId(vid)) {
      return [ERR.ARG];
    }
    if (repo.atLimit()) {
      return [ERR.LIMIT];
    }
    if (repo.get(vid) !== null) {
      return [ERR.DUP];
    }
    const power = parseIntBounded(line.args[2], 0, 100);
    if (power.error !== null) {
      return [power.error];
    }
    const grip = parseIntBounded(line.args[3], 0, 100);
    if (grip.error !== null) {
      return [grip.error];
    }
    const durability = parseIntBounded(line.args[4], 0, 100);
    if (durability.error !== null) {
      return [durability.error];
    }
    const built = domain.buildVehicle(vid, cls, power.value, grip.value, durability.value);
    if (built.error !== null) {
      return [built.error];
    }
    journal.record("REGISTER", repo.snapshot());
    repo.add(built.vehicle);
    return [`OK REGISTER vid=${vid} class=${cls} power=${power.value} grip=${grip.value} durability=${durability.value}`];
  }

  function tune(line) {
    const arity = checkArity(line, 3);
    if (arity !== null) {
      return [arity];
    }
    const vid = line.args[0];
    const vehicle = repo.get(vid);
    if (vehicle === null) {
      return [ERR.NOT_FOUND];
    }
    const dp = parseIntBounded(line.args[1], -MAX_DELTA, MAX_DELTA);
    if (dp.error !== null) {
      return [dp.error];
    }
    const dg = parseIntBounded(line.args[2], -MAX_DELTA, MAX_DELTA);
    if (dg.error !== null) {
      return [dg.error];
    }
    journal.record("TUNE", repo.snapshot());
    const power = domain.clampAttr(vehicle.power + dp.value);
    const grip = domain.clampAttr(vehicle.grip + dg.value);
    repo.tuned(vid, power, grip);
    return [`OK TUNE vid=${vid} power=${power} grip=${grip}`];
  }

  function run(line) {
    const arity = checkArity(line, 2);
    if (arity !== null) {
      return [arity];
    }
    const vid = line.args[0];
    const stage = line.args[1].toLowerCase();
    const vehicle = repo.get(vid);
    if (vehicle === null) {
      return [ERR.NOT_FOUND];
    }
    if (repo.resultLimit()) {
      return [ERR.LIMIT];
    }
    const time = domain.raceTime(vehicle, stage);
    if (time === null) {
      return [ERR.ARG];
    }
    const previous = repo.bestTime(vid, stage);
    const improved = previous === null || time < previous;
    journal.record("RUN", repo.snapshot());
    repo.addResult(vid, stage, time);
    return [`OK RUN vid=${vid} stage=${stage} time=${time} best=${improved ? 1 : 0}`];
  }

  function rollback(line) {
    const arity = checkArity(line, 1);
    if (arity !== null) {
      return [arity];
    }
    const count = parseIntBounded(line.args[0], 1, 1000);
    if (count.error !== null) {
      return [count.error];
    }
    const outcome = journal.revert(repo, count.value);
    if (outcome.error !== null) {
      return [outcome.error];
    }
    return [`OK ROLLBACK reverted=${outcome.reverted} journal=${journal.size()}`];
  }

  return { register, tune, run, rollback };
}

module.exports = { createEngine, MAX_DELTA };
