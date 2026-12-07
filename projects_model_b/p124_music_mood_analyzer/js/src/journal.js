"use strict";

const JOURNAL_CAP = 512;
const ENTRY_KINDS = ["REGISTER", "UPDATE", "REMOVE"];

function createJournal(capacity = JOURNAL_CAP) {
  const entries = [];
  let dropped = 0;

  function size() {
    return entries.length;
  }

  function isEmpty() {
    return entries.length === 0;
  }

  function push(kind, ident, snapshot) {
    if (!ENTRY_KINDS.includes(kind)) {
      throw new Error("bad journal kind");
    }
    entries.push({ kind, id: ident, snapshot });
    while (entries.length > capacity) {
      entries.shift();
      dropped += 1;
    }
  }

  function pop() {
    if (entries.length === 0) {
      return undefined;
    }
    return entries.pop();
  }

  function peek() {
    if (entries.length === 0) {
      return undefined;
    }
    return entries[entries.length - 1];
  }

  function kinds() {
    const labels = Object.create(null);
    for (const entry of entries) {
      labels[entry.kind] = (labels[entry.kind] || 0) + 1;
    }
    return labels;
  }

  return { size, isEmpty, push, pop, peek, kinds, dropped: () => dropped };
}

module.exports = { JOURNAL_CAP, ENTRY_KINDS, createJournal };
