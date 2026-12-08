"use strict";

const { createPlayer, applyDelta } = require("./domain");
const {
  makeError,
  expectArity,
  decodeId,
  decodeDelta,
  decodeLimit,
  decodeName,
  decodeGame,
} = require("./lexer");

// Stateful command handlers for mutations and journal-backed rollback.

function createOperations(registry, journal) {
  function register(tokens) {
    expectArity(tokens, 4, 4);
    const pid = decodeId(tokens[1]);
    const name = decodeName(tokens[2]);
    const game = decodeGame(tokens[3]);
    if (registry.get(pid) !== null) {
      throw makeError("DUP", "id", pid);
    }
    const player = createPlayer(pid, name, game);
    registry.add(player);
    journal.recordRegister(pid);
    return [`OK REGISTER id=${pid} name=${name} game=${game} score=0 plays=0`];
  }

  function update(tokens) {
    expectArity(tokens, 3, 3);
    const pid = decodeId(tokens[1]);
    const delta = decodeDelta(tokens[2]);
    const player = registry.get(pid);
    if (player === null) {
      throw makeError("NOTFOUND", "id", pid);
    }
    const before = [player.score, player.plays];
    const outcome = applyDelta(player, delta);
    journal.recordUpdate(pid, before);
    registry.counters.updates += 1;
    const line = `OK UPDATE id=${pid} score=${player.score} delta=${delta} ` +
      `plays=${player.plays} clamped=${outcome.clamped} alert=${outcome.alert}`;
    return [line];
  }

  function remove(tokens) {
    expectArity(tokens, 2, 2);
    const pid = decodeId(tokens[1]);
    const player = registry.get(pid);
    if (player === null) {
      throw makeError("NOTFOUND", "id", pid);
    }
    const state = [player.score, player.plays];
    const game = player.game;
    const score = player.score;
    journal.recordRemove(player, state);
    registry.remove(pid);
    return [`OK REMOVE id=${pid} game=${game} score=${score} removed=1`];
  }

  function rollback(tokens) {
    expectArity(tokens, 2, 2);
    const count = decodeLimit(tokens[1], 1, 100, "count");
    const reverted = journal.revert(count, registry);
    return [`OK ROLLBACK requested=${count} reverted=${reverted} players=${registry.total()}`];
  }

  return { register, update, remove, rollback };
}

module.exports = { createOperations };
