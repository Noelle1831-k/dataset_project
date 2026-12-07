"use strict";

const MAX_HISTORY = 64;

function createJournal() {
  const history = [];

  return {
    record(snapshot) {
      if (history.length >= MAX_HISTORY) {
        history.splice(0, 1);
      }
      history.push(snapshot);
    },
    available() {
      return history.length;
    },
    rollback(registry, steps) {
      if (steps < 1 || steps > history.length) {
        return ["ERR NO_HISTORY"];
      }
      const target = history[history.length - steps];
      history.splice(history.length - steps, steps);
      registry.restore(target);
      return [`OK ROLLBACK steps=${steps} count=${registry.count()}`];
    },
  };
}

module.exports = { createJournal, MAX_HISTORY };
