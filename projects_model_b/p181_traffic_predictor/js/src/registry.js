"use strict";

const { cloneSegment } = require("./domain");

function compareIds(left, right) {
  if (left.sid < right.sid) {
    return -1;
  }
  if (left.sid > right.sid) {
    return 1;
  }
  return 0;
}

function createRegistry() {
  const items = new Map();

  function add(segment) {
    if (items.has(segment.sid)) {
      return false;
    }
    items.set(segment.sid, segment);
    return true;
  }

  function lookup(sid) {
    return items.get(sid) || null;
  }

  function remove(sid) {
    return items.delete(sid);
  }

  function count() {
    return items.size;
  }

  function segments() {
    const rows = [];
    for (const segment of items.values()) {
      rows.push(segment);
    }
    rows.sort(compareIds);
    return rows;
  }

  function openSegments() {
    return segments().filter((segment) => segment.status === "OPEN");
  }

  function inCorridor(corridor) {
    return segments().filter((segment) => segment.corridor === corridor);
  }

  function openCount() {
    let total = 0;
    for (const segment of items.values()) {
      if (segment.status === "OPEN") {
        total += 1;
      }
    }
    return total;
  }

  function snapshot() {
    return segments().map(cloneSegment);
  }

  function restore(rows) {
    items.clear();
    for (const row of rows) {
      items.set(row.sid, cloneSegment(row));
    }
  }

  return {
    add,
    lookup,
    remove,
    count,
    segments,
    openSegments,
    inCorridor,
    openCount,
    snapshot,
    restore
  };
}

module.exports = { createRegistry };
