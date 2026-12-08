"use strict";

const { buildPlayer, snapshot, totalScore } = require("./domain");
const { createJournal } = require("./journal");
const { LexError, boundedInt, checkKeys, decodeWord, metricName } = require("./lexer");
const { createRegistry } = require("./registry");

function createOperationEngine() {
  const registry = createRegistry();
  const journal = createJournal();

  function requirePlayer(name) {
    const player = registry.require(name);
    if (player === null) {
      throw new LexError("NOT_FOUND");
    }
    return player;
  }

  function handleRegister(args) {
    checkKeys(args, ["name", "sport"], ["name", "sport"]);
    const name = decodeWord(args.name);
    const sport = decodeWord(args.sport);
    if (registry.get(name) !== null) {
      throw new LexError("EXISTS");
    }
    registry.add(buildPlayer(name, sport));
    return `OK REGISTER name=${name} sport=${sport}`;
  }

  function handleUpdate(args) {
    checkKeys(args, ["player", "metric", "value"], ["player", "metric", "value"]);
    const name = decodeWord(args.player);
    const metric = metricName(args);
    const value = boundedInt(args, "value", 0, 100);
    const player = requirePlayer(name);
    const before = snapshot(player);
    player.metrics[metric] = value;
    registry.noteUpdate();
    journal.record(name, before, snapshot(player));
    return `OK UPDATE player=${name} metric=${metric} value=${value} total=${totalScore(player)}`;
  }

  function handleRemove(args) {
    checkKeys(args, ["player"], ["player"]);
    const name = decodeWord(args.player);
    requirePlayer(name);
    registry.remove(name);
    journal.clear(name);
    return `OK REMOVE player=${name}`;
  }

  function handleRollback(args) {
    checkKeys(args, ["player", "steps"], ["player", "steps"]);
    const name = decodeWord(args.player);
    const steps = boundedInt(args, "steps", 1, 100);
    const player = requirePlayer(name);
    const actual = journal.rollback(player, steps);
    return `OK ROLLBACK player=${name} steps=${actual} total=${totalScore(player)}`;
  }

  return { registry, journal, handleRegister, handleUpdate, handleRemove, handleRollback };
}

module.exports = { createOperationEngine };
