"use strict";

/** Indexed entity repository built as a closure factory. */

const { STATUS, cloneMatch } = require("./domain");

function createRegistry() {
  const items = [];
  const index = new Map();

  function add(match) {
    /** Insert a fresh entity; false when the id is already registered. */
    if (index.has(match.mid)) {
      return false;
    }
    index.set(match.mid, items.length);
    items.push(match);
    return true;
  }

  function get(mid) {
    /** Lookup helper returning the live entity or null. */
    const slot = index.get(mid);
    if (slot === undefined) {
      return null;
    }
    return items[slot];
  }

  function count() {
    /** Number of registered fixtures. */
    return items.length;
  }

  function allMatches() {
    /** Copy of the insertion-ordered view. */
    return items.slice();
  }

  function counts() {
    /** Aggregate counters keyed by lifecycle status. */
    const summary = { PENDING: 0, PREDICTED: 0, RESOLVED: 0 };
    for (let i = 0; i < items.length; i += 1) {
      summary[items[i].status] += 1;
    }
    return summary;
  }

  function sports() {
    /** Distinct sports present, ascending. */
    const present = new Set();
    for (const match of items) {
      present.add(match.sport);
    }
    return Array.from(present).sort();
  }

  function snapshot() {
    /** Detached deep copy of the whole repository. */
    const frozen = createRegistry();
    for (const match of items) {
      frozen.add(cloneMatch(match));
    }
    return frozen;
  }

  function restore(frozen) {
    /** Replace live state from a snapshot without aliasing it. */
    items.length = 0;
    index.clear();
    for (const match of frozen.allMatches()) {
      add(cloneMatch(match));
    }
    return items.length;
  }

  return { add, get, count, allMatches, counts, sports, snapshot, restore };
}

module.exports = { createRegistry };
