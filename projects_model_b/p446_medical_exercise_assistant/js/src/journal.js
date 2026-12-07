"use strict";

function createJournal() {
  const frames = [];
  let transactions = 0;

  function record(registry) {
    frames.push(registry.snapshot());
    transactions += 1;
  }

  function rollback(registry, steps) {
    if (steps < 1 || steps > 50) return "ERR RANGE";
    if (frames.length === 0) return "ERR EMPTY";
    if (steps > frames.length) return "ERR EMPTY";
    for (let index = 0; index < steps; index += 1) {
      registry.restore(frames.pop());
    }
    return "OK ROLLBACK steps=" + steps;
  }

  return { record, rollback, depth: () => frames.length,
    transactionCount: () => transactions };
}

module.exports = { createJournal };
