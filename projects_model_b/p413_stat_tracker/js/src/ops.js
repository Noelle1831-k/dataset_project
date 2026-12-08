"use strict";

const { STAT_MAX, createPlayer, scoreOf } = require("./domain");
const {
  ParseError, checkKeys, parseUint, validateId, validateName, validateRole,
  validateSport,
} = require("./lexer");

function has(args, key) {
  return Object.prototype.hasOwnProperty.call(args, key);
}

function createOperations(registry, journal) {
  function register(args) {
    checkKeys(args, ["id", "name", "sport", "role"]);
    for (const key of ["id", "name", "sport", "role"]) {
      if (!has(args, key)) {
        throw new ParseError("BAD_ARG");
      }
    }
    const pid = validateId(args.id);
    const name = validateName(args.name);
    const sport = validateSport(args.sport);
    const role = validateRole(args.role);
    if (registry.get(pid) !== undefined) {
      throw new ParseError("DUPLICATE_ID");
    }
    journal.record("REGISTER", registry);
    registry.add(createPlayer(pid, name, sport, role));
    return { ok: true, stop: false, lines: [
      `OK REGISTER id=${pid} name=${name} sport=${sport} role=${role} score=0`,
    ] };
  }

  function update(args) {
    checkKeys(args, ["id", "name", "role"]);
    if (!has(args, "id")) {
      throw new ParseError("BAD_ARG");
    }
    const pid = validateId(args.id);
    if (!has(args, "name") && !has(args, "role")) {
      throw new ParseError("BAD_ARG");
    }
    const player = registry.get(pid);
    if (player === undefined) {
      throw new ParseError("NOT_FOUND");
    }
    const name = has(args, "name") ? validateName(args.name) : player.name;
    const role = has(args, "role") ? validateRole(args.role) : player.role;
    journal.record("UPDATE", registry);
    player.name = name;
    player.role = role;
    return { ok: true, stop: false, lines: [
      `OK UPDATE id=${pid} name=${name} role=${role}`,
    ] };
  }

  function record(args) {
    checkKeys(args, ["id", "goals", "assists", "saves"]);
    if (!has(args, "id")) {
      throw new ParseError("BAD_ARG");
    }
    const pid = validateId(args.id);
    const player = registry.get(pid);
    if (player === undefined) {
      throw new ParseError("NOT_FOUND");
    }
    const deltas = {};
    for (const key of ["goals", "assists", "saves"]) {
      deltas[key] = has(args, key) ? parseUint(args[key]) : 0;
    }
    if (!(deltas.goals > 0 || deltas.assists > 0 || deltas.saves > 0)) {
      throw new ParseError("BAD_ARG");
    }
    for (const key of ["goals", "assists", "saves"]) {
      if (player[key] + deltas[key] > STAT_MAX) {
        throw new ParseError("STAT_OVERFLOW");
      }
    }
    journal.record("RECORD", registry);
    for (const key of ["goals", "assists", "saves"]) {
      player[key] += deltas[key];
    }
    return { ok: true, stop: false, lines: [
      `OK RECORD id=${pid} goals=${player.goals} assists=${player.assists} ` +
      `saves=${player.saves} score=${scoreOf(player)}`,
    ] };
  }

  function remove(args) {
    checkKeys(args, ["id"]);
    if (!has(args, "id")) {
      throw new ParseError("BAD_ARG");
    }
    const pid = validateId(args.id);
    if (registry.get(pid) === undefined) {
      throw new ParseError("NOT_FOUND");
    }
    journal.record("REMOVE", registry);
    registry.remove(pid);
    return { ok: true, stop: false, lines: [`OK REMOVE id=${pid}`] };
  }

  function rollback(args) {
    checkKeys(args, ["steps"]);
    const steps = has(args, "steps") ? parseUint(args.steps, 10000) : 1;
    const result = journal.rollback(steps, registry);
    if (result === null) {
      throw new ParseError("ROLLBACK_RANGE");
    }
    return { ok: true, stop: false, lines: [
      `OK ROLLBACK steps=${steps} seq=${result.seq} players=${result.count}`,
    ] };
  }

  return { register, update, record, remove, rollback };
}

module.exports = { createOperations };
