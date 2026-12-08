"use strict";

// Per-quest checkpoint journal with deterministic rollback replay.

const { DomainError, copyQuest } = require("./domain");

function createJournal() {
  const histories = new Map();

  function record(quest) {
    if (!histories.has(quest.id)) {
      histories.set(quest.id, []);
    }
    histories.get(quest.id).push(quest);
  }

  function historySize(questId) {
    return histories.has(questId) ? histories.get(questId).length : 0;
  }

  function rollback(questId, steps) {
    const history = histories.get(questId);
    if (!history || steps <= 0 || steps >= history.length) {
      throw new DomainError("HISTORY");
    }
    history.splice(history.length - steps, steps);
    return copyQuest(history[history.length - 1]);
  }

  function checkpointIds() {
    return Array.from(histories.keys()).filter((key) => histories.get(key).length > 0);
  }

  return { record, historySize, rollback, checkpointIds };
}

module.exports = { createJournal };
