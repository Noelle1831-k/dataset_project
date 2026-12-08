"use strict";

const domain = require("./domain");
const lexer = require("./lexer");
const metrics = require("./metrics");
const { createJournal } = require("./journal");
const { createRegistry } = require("./registry");

function failure(code) {
  return ["ERR " + code];
}

// Factory exposing the stateful command set over one registry and journal.
function createEngine() {
  const registry = createRegistry();
  const journal = createJournal();

  function create(pairs) {
    const allowed = ["id", "board", "players", "difficulty", "resources"];
    if (!lexer.noExtraKeys(pairs, allowed)) {
      return failure("ARG");
    }
    const cid = pairs.id;
    if (cid === undefined || !lexer.patternId(cid, 16)) {
      return failure("ARG");
    }
    const board = lexer.wordField(pairs, "board", domain.BOARDS);
    if (board.code) {
      return failure(board.code);
    }
    const players = lexer.intField(pairs, "players", domain.MIN_PLAYERS, domain.MAX_PLAYERS);
    if (players.code) {
      return failure(players.code);
    }
    const difficulty = lexer.intField(pairs, "difficulty", domain.MIN_DIFFICULTY,
      domain.MAX_DIFFICULTY);
    if (difficulty.code) {
      return failure(difficulty.code);
    }
    const resources = lexer.intField(pairs, "resources", 0, domain.MAX_RESOURCES);
    if (resources.code) {
      return failure(resources.code);
    }
    if (registry.has(cid)) {
      return failure("DUPLICATE");
    }
    journal.record(registry.snapshot());
    const challenge = domain.makeChallenge(cid, board.value, players.value,
      difficulty.value, resources.value);
    registry.add(challenge);
    const score = metrics.scoreOf(challenge);
    return ["OK CREATE id=" + cid + " score=" + score + " tier=" + metrics.tierOf(score)];
  }

  function config(pairs) {
    const allowed = ["id", "key", "value"];
    if (!lexer.noExtraKeys(pairs, allowed) || pairs.id === undefined) {
      return failure("ARG");
    }
    const cid = pairs.id;
    if (!lexer.patternId(cid, 16)) {
      return failure("ARG");
    }
    const key = lexer.wordField(pairs, "key", ["board", "players", "difficulty", "resources"]);
    if (key.code) {
      return failure(key.code);
    }
    let value;
    if (key.value === "board") {
      const decoded = lexer.wordField(pairs, "value", domain.BOARDS);
      if (decoded.code) {
        return failure(decoded.code);
      }
      value = decoded.value;
    } else {
      const bounds = {
        players: [domain.MIN_PLAYERS, domain.MAX_PLAYERS],
        difficulty: [domain.MIN_DIFFICULTY, domain.MAX_DIFFICULTY],
        resources: [0, domain.MAX_RESOURCES],
      }[key.value];
      const decoded = lexer.intField(pairs, "value", bounds[0], bounds[1]);
      if (decoded.code) {
        return failure(decoded.code);
      }
      value = decoded.value;
    }
    const challenge = registry.get(cid);
    if (challenge === undefined) {
      return failure("NOT_FOUND");
    }
    journal.record(registry.snapshot());
    domain.setConfig(challenge, key.value, value);
    const rev = registry.bump();
    return ["OK CONFIG id=" + cid + " rev=" + rev];
  }

  function mission(pairs) {
    const allowed = ["id", "name", "target", "type"];
    if (!lexer.noExtraKeys(pairs, allowed) || pairs.id === undefined) {
      return failure("ARG");
    }
    const cid = pairs.id;
    if (!lexer.patternId(cid, 16)) {
      return failure("ARG");
    }
    const name = pairs.name;
    if (name === undefined || !lexer.patternId(name, 12)) {
      return failure("ARG");
    }
    const target = lexer.intField(pairs, "target", 1, 99);
    if (target.code) {
      return failure(target.code);
    }
    const kind = lexer.wordField(pairs, "type", domain.MISSION_KINDS, false);
    if (kind.code) {
      return failure(kind.code);
    }
    const challenge = registry.get(cid);
    if (challenge === undefined) {
      return failure("NOT_FOUND");
    }
    if (challenge.missions.length >= domain.MAX_MISSIONS) {
      return failure("LIMIT");
    }
    for (const existing of challenge.missions) {
      if (existing.name === name) {
        return failure("DUPLICATE");
      }
    }
    journal.record(registry.snapshot());
    domain.attachMission(challenge, name, kind.value || "CONQUER", target.value);
    registry.bump();
    return ["OK MISSION id=" + cid + " missions=" + domain.missionCount(challenge) +
      " targets=" + domain.missionTargets(challenge)];
  }

  function score(pairs) {
    if (!lexer.noExtraKeys(pairs, ["id"]) || pairs.id === undefined) {
      return failure("ARG");
    }
    const cid = pairs.id;
    if (!lexer.patternId(cid, 16)) {
      return failure("ARG");
    }
    const challenge = registry.get(cid);
    if (challenge === undefined) {
      return failure("NOT_FOUND");
    }
    const value = metrics.scoreOf(challenge);
    return ["OK SCORE id=" + cid + " score=" + value + " tier=" + metrics.tierOf(value) +
      " alerts=" + metrics.alertsOf(challenge)];
  }

  function rollback(pairs) {
    if (!lexer.noExtraKeys(pairs, ["n"]) || pairs.n === undefined) {
      return failure("ARG");
    }
    const steps = lexer.intField(pairs, "n", 1, 200);
    if (steps.code) {
      return failure(steps.code);
    }
    const result = journal.undo(steps.value);
    if (result.code) {
      return failure(result.code);
    }
    registry.restore(result.snapshot);
    return ["OK ROLLBACK restored=" + steps.value + " rev=" + registry.getRev()];
  }

  return { registry, journal, create, config, mission, score, rollback };
}

module.exports = { createEngine, failure };
