"use strict";
// Delta journal used to reverse provider and quote mutations.
function createJournal() {
  const entries = [];

  function recordProvider(index) {
    entries.push({ kind: "provider", index });
  }

  function recordDiscount(index, oldDiscount) {
    entries.push({ kind: "discount", index, oldDiscount });
  }

  function recordQuotes(oldCount) {
    entries.push({ kind: "quotes", oldCount });
  }

  function pop() {
    if (entries.length === 0) return undefined;
    return entries.pop();
  }

  return {
    recordProvider,
    recordDiscount,
    recordQuotes,
    pop,
    count: () => entries.length,
    entries,
  };
}

module.exports = { createJournal };
