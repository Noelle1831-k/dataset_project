/* Indexed repository factory with counters and sequence tracking. */

const MAX_ENTRIES = require("./domain").MAX_ENTRIES;

function createRegistry() {
  const entries = new Map();
  const order = new Map();
  const counters = { log: 0, update: 0, remove: 0, rollback: 0 };
  let nextSeq = 1;

  function has(sid) {
    return entries.has(sid);
  }

  function lookup(sid) {
    const entry = entries.get(sid);
    return entry === undefined ? null : entry;
  }

  function seqOf(sid) {
    const seq = order.get(sid);
    return seq === undefined ? 0 : seq;
  }

  function size() {
    return entries.size;
  }

  function full() {
    return entries.size >= MAX_ENTRIES;
  }

  function add(entry, seq) {
    if (entries.has(entry.sid)) {
      return false;
    }
    const slot = seq === undefined ? nextSeq : seq;
    if (seq === undefined) {
      nextSeq += 1;
    } else if (nextSeq <= seq) {
      nextSeq = seq + 1;
    }
    entries.set(entry.sid, entry);
    order.set(entry.sid, slot);
    counters.log += 1;
    return true;
  }

  function replace(entry, seq) {
    if (!entries.has(entry.sid)) {
      return false;
    }
    entries.set(entry.sid, entry);
    if (seq !== undefined) {
      order.set(entry.sid, seq);
    }
    counters.update += 1;
    return true;
  }

  function remove(sid) {
    const entry = lookup(sid);
    if (entry === null) {
      return null;
    }
    entries.delete(sid);
    order.delete(sid);
    counters.remove += 1;
    return entry;
  }

  function allEntries() {
    const pairs = Array.from(order.entries()).sort((left, right) => left[1] - right[1]);
    const rows = [];
    for (const pair of pairs) {
      const entry = entries.get(pair[0]);
      if (entry !== undefined) {
        rows.push(entry);
      }
    }
    return rows;
  }

  function renderIndex() {
    return Array.from(order.entries())
      .sort()
      .map((pair) => `IDX ${pair[0]} ${pair[1]}`);
  }

  return {
    has, lookup, seqOf, size, full, add, replace, remove,
    allEntries, renderIndex, counters,
  };
}

module.exports = { createRegistry };
