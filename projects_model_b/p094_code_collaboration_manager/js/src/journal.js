"use strict";

function createJournal(limit) {
  const cap = limit === undefined ? 20000 : limit;
  const entries = [];

  function push(op, eid, prev) {
    entries.push({ op, eid, prev });
    if (entries.length > cap) {
      entries.shift();
    }
    return entries[entries.length - 1];
  }

  function pop() {
    if (entries.length === 0) {
      return null;
    }
    return entries.pop();
  }

  function size() {
    return entries.length;
  }

  function lastOp() {
    if (entries.length === 0) {
      return "NONE";
    }
    return entries[entries.length - 1].op;
  }

  function history(limit) {
    const take = limit === undefined ? 5 : limit;
    return entries.slice(-take).map((entry) => entry.op);
  }

  function clear() {
    entries.length = 0;
  }

  return { push, pop, size, lastOp, history, clear };
}

module.exports = { createJournal };
