"use strict";

function createJournal(capacity = 4096) {
  const entries = [];

  function record(ident, snippet) {
    if (entries.length >= capacity) throw new Error("journal full");
    entries.push({ ident, snippet });
  }

  function take(steps) {
    if (steps > entries.length) return null;
    const out = [];
    for (let count = 0; count < steps; count += 1) out.push(entries.pop());
    return out;
  }

  return {
    record,
    take,
    length: () => entries.length,
    clear: () => entries.splice(0, entries.length),
  };
}

module.exports = { createJournal };
