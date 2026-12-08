"use strict";

const { CLASSES, clamp, createDriver, scoreRun, trackProfile, tierFor } = require("./domain");
const { LexError, parseInteger, parseUnsigned, requireDriverId } = require("./lexer");

const INT64_MAX = 9223372036854775807;

function createEngine(registry, journal) {
  function commit(kind, mutate) {
    journal.record(kind, registry.snapshot());
    mutate();
  }

  function opInit(tokens) {
    trackProfile(tokens[1]);
    const grip = parseUnsigned(tokens[2], 0, 1000);
    commit("INIT", () => registry.setSession({ track: tokens[1], surfaceGrip: grip }));
    return ["OK INIT track=" + tokens[1] + " grip=" + grip];
  }

  function opRegister(tokens) {
    const driverId = requireDriverId(tokens[1]);
    if (!CLASSES.includes(tokens[2])) {
      throw new LexError("ARG");
    }
    const grip = parseUnsigned(tokens[3], 0, 1000);
    const power = parseUnsigned(tokens[4], 0, 1000);
    const driver = createDriver(driverId, tokens[2], grip, power);
    commit("REGISTER", () => registry.add(driver));
    return ["OK REGISTER id=" + driverId + " class=" + tokens[2] + " grip=" + grip + " power=" + power];
  }

  function opRun(tokens) {
    const driverId = requireDriverId(tokens[1]);
    const sector = parseUnsigned(tokens[2], 1, 5);
    const speed = parseUnsigned(tokens[3], 0, 400);
    const angle = parseUnsigned(tokens[4], 0, 89);
    const taps = parseUnsigned(tokens[5], 0, 9);
    const session = registry.getSession();
    if (session === null) {
      throw new LexError("NO_SESSION");
    }
    const driver = registry.get(driverId);
    const result = scoreRun(driver, session, sector, speed, angle, taps);
    const score = result.score;
    if (driver.total + score > INT64_MAX) {
      throw new LexError("OVERFLOW");
    }
    commit("RUN", () => {
      driver.runs += 1;
      driver.total += score;
      if (score > driver.best) {
        driver.best = score;
      }
      driver.spins += result.spin ? 1 : 0;
      driver.grade = result.grade;
    });
    return ["OK RUN id=" + driverId + " track=" + session.track + " sector=" + sector +
      " score=" + score + " grade=" + result.grade + " total=" + driver.total +
      " spins=" + driver.spins];
  }

  function opTune(tokens) {
    const driverId = requireDriverId(tokens[1]);
    const gripDelta = parseInteger(tokens[2], -400, 400);
    const powerDelta = parseInteger(tokens[3], -400, 400);
    const driver = registry.get(driverId);
    const grip = clamp(driver.grip + gripDelta, 0, 1000);
    const power = clamp(driver.power + powerDelta, 0, 1000);
    commit("TUNE", () => {
      driver.grip = grip;
      driver.power = power;
    });
    return ["OK TUNE id=" + driverId + " grip=" + grip + " power=" + power];
  }

  function opInspect(tokens) {
    const driver = registry.get(requireDriverId(tokens[1]));
    return ["DRIVER id=" + driver.id + " class=" + driver.carClass + " grip=" + driver.grip +
      " power=" + driver.power + " runs=" + driver.runs + " total=" + driver.total +
      " best=" + driver.best + " tier=" + tierFor(driver.total) + " grade=" + driver.grade +
      " spins=" + driver.spins];
  }

  function opRollback(tokens) {
    const steps = parseUnsigned(tokens[1], 1, 256);
    const outcome = journal.rollback(steps);
    registry.restore(outcome.snapshot);
    return ["OK ROLLBACK steps=" + outcome.steps + " runs=" + registry.totalRuns() +
      " drivers=" + registry.count()];
  }

  return { registry, journal, opInit, opRegister, opRun, opTune, opInspect, opRollback };
}

module.exports = { createEngine };
