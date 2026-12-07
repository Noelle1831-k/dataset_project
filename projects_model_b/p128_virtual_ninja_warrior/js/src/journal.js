'use strict';

const { cloneNinja } = require('./domain');
const { LexError } = require('./lexer');

function createJournal() {
  const entries = [];

  function record(kind, ident, previous) {
    const snapshot = previous === undefined || previous === null ? null : cloneNinja(previous);
    entries.push({ kind, ident, previous: snapshot });
  }

  function depth() {
    return entries.length;
  }

  function rollback(steps, registry) {
    if (entries.length === 0) {
      throw new LexError('EMPTY');
    }
    if (steps > entries.length) {
      throw new LexError('RANGE');
    }
    for (let index = 0; index < steps; index += 1) {
      const entry = entries.pop();
      if (entry.kind === 'add') {
        registry.remove(entry.ident);
      } else {
        registry.put(cloneNinja(entry.previous));
      }
    }
    return steps;
  }

  return { record, depth, rollback };
}

module.exports = { createJournal };
