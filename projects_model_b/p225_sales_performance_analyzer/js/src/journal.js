'use strict';

// Snapshot journal: records mutations and replays backward on demand.

const { LexError, decodeInt } = require('./lexer');

function createJournal(capacity) {
  const limit = capacity || 1024;
  const entries = [];
  let counter = 0;

  function record(kind, target, snapshot) {
    counter += 1;
    const entry = { seq: counter, kind, target, snapshot };
    entries.push(entry);
    if (entries.length > limit) {
      entries.shift();
    }
    return entry;
  }

  function depth() {
    return entries.length;
  }

  function seq() {
    return entries.length === 0 ? 0 : entries[entries.length - 1].seq;
  }

  function last(count) {
    if (count <= 0) {
      return [];
    }
    return entries.slice(Math.max(0, entries.length - count));
  }

  function parseDepth(fields) {
    const keys = Object.keys(fields);
    if (!Object.prototype.hasOwnProperty.call(fields, 'n') || keys.length !== 1) {
      throw new LexError('ERR BAD_ARG', 'n');
    }
    return decodeInt(fields.n, 1, 50, 'n');
  }

  function rollback(steps) {
    if (entries.length === 0) {
      throw new LexError('ERR EMPTY', 'journal');
    }
    if (steps > entries.length) {
      throw new LexError('ERR BAD_ARG', 'depth');
    }
    const cut = entries.length - steps;
    const snapshot = entries[cut].snapshot;
    entries.length = cut;
    counter = entries.length === 0 ? 0 : entries[entries.length - 1].seq;
    return { snapshot, undone: steps, seq: counter };
  }

  function describe() {
    return entries.map((entry) => entry.seq + ':' + entry.kind + ':' + entry.target);
  }

  return { record, depth, seq, last, parseDepth, rollback, describe };
}

module.exports = { createJournal };
