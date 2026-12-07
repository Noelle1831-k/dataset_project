"use strict";

const domain = require("./domain");

function createOperationEngine(registry, journal) {
  let seq = 0;

  function initialize(args) {
    const config = domain.buildConfig(args);
    if (config === null) {
      return { lines: ["ERR RANGE"] };
    }
    registry.reset(config);
    journal.clear();
    seq = 0;
    const line = "OK INIT seed=" + config.seed + " players=" + config.players +
      " dice=" + config.dice + " sides=" + config.sides;
    return { lines: [line] };
  }

  function roll() {
    if (!registry.isReady()) {
      return { lines: ["ERR STATE"] };
    }
    const config = registry.getConfig();
    const before = registry.getSeed();
    const generated = domain.rollValues(before, config.dice, config.sides);
    seq += 1;
    const player = domain.playerId(seq, config.players);
    const record = domain.makeRoll(seq, player, config.players,
      generated.values, generated.seed);
    record.seed_before = before;
    registry.addRoll(record);
    journal.record(record);
    const diceText = generated.values.join(",");
    const line = "OK ROLL seq=" + record.seq + " player=" + record.player +
      " round=" + record.round + " dice=" + diceText + " total=" + record.total;
    return { lines: [line] };
  }

  function undo() {
    const record = journal.undo();
    if (record === null) {
      return { lines: ["ERR EMPTY"] };
    }
    const actual = registry.undoRoll();
    seq -= 1;
    return { lines: ["OK UNDO seq=" + actual.seq + " restored_seed=" + registry.getSeed()] };
  }

  function state() {
    if (!registry.isReady()) {
      return { lines: ["ERR STATE"] };
    }
    const config = registry.getConfig();
    const line = "OK STATE seed=" + registry.getSeed() + " players=" + config.players +
      " dice=" + config.dice + " sides=" + config.sides + " rolls=" + registry.count() +
      " player=" + registry.nextPlayer() + " round=" + registry.nextRound() +
      " scores=" + registry.scoreText();
    return { lines: [line] };
  }

  return { initialize, roll, undo, state };
}

module.exports = { createOperationEngine };
