"use strict";

const { MAX_JOURNAL } = require("./domain");

function createJournal() {
  const entries = [];

  function capacityLeft() {
    return MAX_JOURNAL - entries.length;
  }

  function snapshot(team) {
    return {
      team: team.team,
      score: team.score,
      ticks: team.ticks,
      updates: team.updates,
    };
  }

  function append(snapshotValue) {
    if (entries.length >= MAX_JOURNAL) {
      return false;
    }
    entries.push(snapshotValue);
    return true;
  }

  function history() {
    return entries.length;
  }

  function rollback(repository, steps) {
    if (steps > entries.length) {
      return { status: "EMPTY", count: entries.length };
    }
    for (let index = 0; index < steps; index += 1) {
      const saved = entries.pop();
      repository.restore(saved);
    }
    return { status: "OK", count: steps };
  }

  return { capacityLeft, snapshot, append, history, rollback, entries };
}

module.exports = { createJournal };
