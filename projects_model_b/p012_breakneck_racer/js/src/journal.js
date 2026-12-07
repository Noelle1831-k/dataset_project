"use strict";

const { Fault } = require("./lexer");

const MAX_JOURNAL = 512;

function createJournal() {
  const actions = [];

  function record(kind, carId, previous, resultCount) {
    actions.push({ kind, carId, previous, resultCount });
    if (actions.length > MAX_JOURNAL) {
      actions.shift();
    }
  }

  function rollback(steps, repository) {
    if (steps < 1 || steps > actions.length) {
      throw new Fault("ROLLBACK");
    }
    for (let count = 0; count < steps; count += 1) {
      const action = actions.pop();
      if (action.previous === null) {
        repository.remove(action.carId);
      } else {
        repository.restore(action.previous);
      }
      repository.truncateResults(action.resultCount);
    }
    return ["OK ROLLBACK steps=" + steps + " remaining=" + actions.length];
  }

  function remaining() {
    return actions.length;
  }

  return { record, rollback, remaining };
}

module.exports = { MAX_JOURNAL, createJournal };
