"use strict";

const lexer = require("./lexer");
const domain = require("./domain");
const { createRegistry } = require("./registry");
const { createJournal } = require("./journal");

function decode(tokens, names) {
  const fields = lexer.parseFields(tokens);
  const error = lexer.requireFields(fields, names);
  return { fields, error };
}

function createOperationEngine() {
  const registry = createRegistry();
  const journal = createJournal();

  function register(tokens) {
    const decoded = decode(tokens, ["driver", "car", "speed", "angle", "combo"]);
    if (decoded.error !== null) {
      return { lines: ["ERR " + decoded.error] };
    }
    const fields = decoded.fields;
    const driver = lexer.parseWord(fields.driver);
    const speed = lexer.parseInteger(fields.speed, 0, 300);
    const angle = lexer.parseInteger(fields.angle, 0, 90);
    const combo = lexer.parseInteger(fields.combo, 1, 20);
    if (driver === null || speed === null || angle === null || combo === null) {
      return { lines: ["ERR BAD_ARG"] };
    }
    if (!domain.CAR_NAMES.includes(fields.car)) {
      return { lines: ["ERR BAD_ARG"] };
    }
    if (registry.contains(driver)) {
      return { lines: ["ERR DUPLICATE"] };
    }
    const run = domain.buildRun(driver, fields.car, speed, angle, combo);
    journal.record("REGISTER", registry);
    registry.put(run);
    return {
      lines: [`OK REGISTER driver=${run.driver} car=${run.car} score=${run.score} class=${run.grade}`],
    };
  }

  function update(tokens) {
    const decoded = decode(tokens, ["driver", "speed", "angle", "combo"]);
    if (decoded.error !== null) {
      return { lines: ["ERR " + decoded.error] };
    }
    const fields = decoded.fields;
    const driver = lexer.parseWord(fields.driver);
    const speed = lexer.parseInteger(fields.speed, 0, 300);
    const angle = lexer.parseInteger(fields.angle, 0, 90);
    const combo = lexer.parseInteger(fields.combo, 1, 20);
    if (driver === null || speed === null || angle === null || combo === null) {
      return { lines: ["ERR BAD_ARG"] };
    }
    const old = registry.resolveRun(driver);
    if (old === null) {
      return { lines: ["ERR NOT_FOUND"] };
    }
    journal.record("UPDATE", registry);
    const run = domain.buildRun(driver, old.car, speed, angle, combo);
    registry.put(run);
    return { lines: [`OK UPDATE driver=${run.driver} score=${run.score} class=${run.grade}`] };
  }

  function remove(tokens) {
    const decoded = decode(tokens, ["driver"]);
    if (decoded.error !== null) {
      return { lines: ["ERR " + decoded.error] };
    }
    const driver = lexer.parseWord(decoded.fields.driver);
    if (driver === null) {
      return { lines: ["ERR BAD_ARG"] };
    }
    if (!registry.contains(driver)) {
      return { lines: ["ERR NOT_FOUND"] };
    }
    journal.record("REMOVE", registry);
    registry.drop(driver);
    return { lines: ["OK REMOVE driver=" + driver] };
  }

  function rollback(tokens) {
    const decoded = decode(tokens, ["steps"]);
    if (decoded.error !== null) {
      return { lines: ["ERR " + decoded.error] };
    }
    const steps = lexer.parseInteger(decoded.fields.steps, 1, 50);
    if (steps === null) {
      return { lines: ["ERR BAD_ARG"] };
    }
    if (journal.depth() === 0) {
      return { lines: ["ERR EMPTY"] };
    }
    const applied = journal.rollback(registry, steps);
    return { lines: [`OK ROLLBACK applied=${applied} count=${registry.count()}`] };
  }

  return { registry, journal, register, update, remove, rollback };
}

module.exports = { createOperationEngine };
