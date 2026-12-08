"use strict";

const { LexError, isIdent, parseInteger, requireKeys } = require("./lexer");
const {
  MIN_ATTR, MAX_ATTR, createDriver, normalizeCar, normalizeTrack, scoreRun, applyRun,
} = require("./domain");

function success(lines) {
  return { ok: true, lines, stop: false };
}

function failure(code) {
  return { ok: false, lines: ["ERR " + code], stop: false };
}

function createOperationEngine(repository, journal) {
  function resolveIdent(fields) {
    if (!isIdent(fields.id)) throw new LexError("bad identifier");
    return fields.id.toLowerCase();
  }

  function decodeAttrs(fields) {
    return [
      parseInteger(fields.grip, MIN_ATTR, MAX_ATTR),
      parseInteger(fields.power, MIN_ATTR, MAX_ATTR),
      parseInteger(fields.style, MIN_ATTR, MAX_ATTR),
    ];
  }

  function register(fields) {
    requireKeys(fields, ["id", "car", "grip", "power", "style"]);
    const ident = resolveIdent(fields);
    const car = normalizeCar(fields.car);
    if (car === null) throw new LexError("bad car");
    const [grip, power, style] = decodeAttrs(fields);
    if (repository.has(ident)) return failure("EXISTS");
    journal.record("REGISTER", ident, null);
    repository.add(createDriver(ident, car, grip, power, style));
    return success(["OK REGISTER " + ident]);
  }

  function tune(fields) {
    requireKeys(fields, ["id", "grip", "power", "style"]);
    const ident = resolveIdent(fields);
    const driver = repository.get(ident);
    if (driver === undefined) return failure("NOT_FOUND");
    const [grip, power, style] = decodeAttrs(fields);
    journal.record("TUNE", ident, repository.snapshotState(driver));
    driver.grip = grip;
    driver.power = power;
    driver.style = style;
    return success(["OK TUNE " + ident + " grip=" + grip + " power=" + power + " style=" + style]);
  }

  function run(fields) {
    requireKeys(fields, ["id", "track", "entry", "angle", "combo", "clean"]);
    const ident = resolveIdent(fields);
    const driver = repository.get(ident);
    if (driver === undefined) return failure("NOT_FOUND");
    const track = normalizeTrack(fields.track);
    if (track === null) throw new LexError("bad track");
    const entry = parseInteger(fields.entry, 10, 200);
    const angle = parseInteger(fields.angle, 5, 90);
    const combo = parseInteger(fields.combo, 0, 10);
    const clean = parseInteger(fields.clean, 0, 1);
    journal.record("RUN", ident, repository.snapshotState(driver));
    const points = scoreRun(driver, track, entry, angle, combo, clean);
    applyRun(driver, points);
    return success(["OK RUN " + ident + " score=" + points + " best=" + driver.best + " runs=" + driver.runs]);
  }

  function undo() {
    const snapshot = journal.pop();
    if (snapshot === null) return failure("EMPTY");
    if (snapshot.state === null) {
      repository.remove(snapshot.id);
    } else {
      repository.restore(repository.materialize(snapshot));
    }
    journal.countReplay();
    return success(["OK UNDO " + snapshot.kind + " " + snapshot.id]);
  }

  return { register, tune, run, undo };
}

module.exports = { createOperationEngine, success, failure };
