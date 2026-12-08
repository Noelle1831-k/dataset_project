"use strict";

// Indexed stroke repository built as a closure with stable sequencing.

const { BRUSHES, cloneStroke } = require("./domain");

function createRegistry() {
  const rows = new Map();
  let nextSequence = 0;

  function count() {
    return rows.size;
  }

  function contains(ident) {
    return rows.has(ident);
  }

  function get(ident) {
    return rows.get(ident) || null;
  }

  function add(stroke) {
    if (!stroke || rows.has(stroke.ident)) {
      return null;
    }
    stroke.sequence = nextSequence;
    nextSequence += 1;
    rows.set(stroke.ident, stroke);
    return stroke;
  }

  function replace(stroke) {
    if (!stroke || !rows.has(stroke.ident)) {
      return null;
    }
    rows.set(stroke.ident, stroke);
    return stroke;
  }

  function remove(ident) {
    if (!rows.has(ident)) {
      return null;
    }
    const row = rows.get(ident);
    rows.delete(ident);
    return row;
  }

  function values() {
    return Array.from(rows.values());
  }

  function snapshot() {
    return values()
      .sort((left, right) => left.sequence - right.sequence)
      .map((row) => cloneStroke(row));
  }

  function restore(snapshotRows) {
    rows.clear();
    let highest = -1;
    for (const row of snapshotRows) {
      const copy = cloneStroke(row);
      rows.set(copy.ident, copy);
      highest = Math.max(highest, copy.sequence);
    }
    nextSequence = highest + 1;
  }

  function countByBrush() {
    const totals = {};
    for (const brush of BRUSHES) {
      totals[brush] = 0;
    }
    for (const row of rows.values()) {
      totals[row.brush] += 1;
    }
    return totals;
  }

  return {
    count,
    contains,
    get,
    add,
    replace,
    remove,
    values,
    snapshot,
    restore,
    countByBrush,
    nextSequence: () => nextSequence,
  };
}

module.exports = { createRegistry };
