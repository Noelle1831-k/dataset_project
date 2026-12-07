"use strict";

const domain = require("./domain");

function createJournal() {
  let history = [];

  function clear() {
    history = [];
  }

  function record(race, registry) {
    history.push({
      race: domain.raceToRecord(race),
      cars: registry.snapshot(),
    });
  }

  function size() {
    return history.length;
  }

  function undo(steps, race, registry) {
    if (steps < 1 || steps > history.length) {
      return { race, error: "EMPTY_HISTORY" };
    }
    const snapshot = history[history.length - steps];
    history.splice(history.length - steps, steps);
    registry.restore(snapshot.cars);
    return { race: domain.raceFromRecord(Object.assign({}, snapshot.race)), error: null };
  }

  return { clear, record, size, undo };
}

module.exports = { createJournal };
