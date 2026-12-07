'use strict';

const { ProtocolError } = require('./lexer');

const JRN_CAPACITY = 96;

function createJournal(capacity = JRN_CAPACITY) {
  const entries = [];

  function depth() {
    return entries.length;
  }

  function capture(registry) {
    const snapshot = registry.snapshot();
    if (entries.length >= capacity) {
      entries.shift();
    }
    entries.push(snapshot);
    return entries.length;
  }

  function rollback(registry, steps) {
    if (steps < 1) {
      throw new ProtocolError('RANGE');
    }
    if (steps > entries.length) {
      throw new ProtocolError('NO_HISTORY');
    }
    const index = entries.length - steps;
    registry.restore(entries[index]);
    entries.length = index;
    return steps;
  }

  function describe() {
    return `depth=${entries.length} capacity=${capacity}`;
  }

  return { depth, capture, rollback, describe, capacity };
}

function replayChain(registry, snapshots, steps) {
  if (steps < 1) {
    throw new ProtocolError('RANGE');
  }
  if (snapshots.length === 0 || steps > snapshots.length) {
    throw new ProtocolError('NO_HISTORY');
  }
  registry.restore(snapshots[snapshots.length - steps]);
  return steps;
}

module.exports = { JRN_CAPACITY, createJournal, replayChain };
