"use strict";

const {
  MAX_DELTA,
  MAX_STEPS,
  MAX_TICK_STEP,
  createTeam,
  applyUpdate,
} = require("./domain");
const { parseInteger } = require("./lexer");

function hasShape(args, required) {
  const keys = Object.keys(args);
  if (keys.length !== required.length) {
    return false;
  }
  for (const key of required) {
    if (!Object.prototype.hasOwnProperty.call(args, key) || args[key] === "") {
      return false;
    }
  }
  return true;
}

function createOperationEngine(repository, journal) {
  function register(args) {
    if (!hasShape(args, ["team"])) {
      return ["ERR ARG"];
    }
    const team = createTeam(args.team);
    if (team === null) {
      return ["ERR ARG"];
    }
    const code = repository.add(team);
    if (code !== null) {
      return ["ERR " + code];
    }
    return ["OK REGISTER team=" + team.team];
  }

  function update(args) {
    if (!hasShape(args, ["team", "delta", "ticks"])) {
      return ["ERR ARG"];
    }
    const teamId = args.team;
    if (createTeam(teamId) === null) {
      return ["ERR ARG"];
    }
    const delta = parseInteger(args.delta, -MAX_DELTA, MAX_DELTA);
    const ticks = parseInteger(args.ticks, 0, MAX_TICK_STEP);
    if (delta === undefined || ticks === undefined) {
      return ["ERR ARG"];
    }
    const team = repository.get(teamId);
    if (team === undefined) {
      return ["ERR NOT_FOUND team=" + teamId];
    }
    if (journal.capacityLeft() <= 0) {
      return ["ERR LIMIT"];
    }
    const snapshot = journal.snapshot(team);
    const code = applyUpdate(team, delta, ticks);
    if (code !== null) {
      return ["ERR " + code];
    }
    journal.append(snapshot);
    return ["OK UPDATE team=" + teamId + " score=" + team.score + " ticks=" + team.ticks];
  }

  function rollback(args) {
    if (!hasShape(args, ["steps"])) {
      return ["ERR ARG"];
    }
    const steps = parseInteger(args.steps, 0, MAX_STEPS);
    if (steps === undefined) {
      return ["ERR ARG"];
    }
    const result = journal.rollback(repository, steps);
    if (result.status !== "OK") {
      return ["ERR EMPTY history=" + result.count];
    }
    return ["OK ROLLBACK restored=" + result.count + " history=" + journal.history()];
  }

  return { register, update, rollback, repository, journal };
}

module.exports = { createOperationEngine, hasShape };
