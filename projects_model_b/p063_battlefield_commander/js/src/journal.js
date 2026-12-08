"use strict";

function createJournal() {
  const entries = [];

  function clear() {
    entries.length = 0;
  }

  function record(kind, state, squads) {
    const stateCopy = Object.assign({}, state);
    const squadCopy = {};
    for (const sid of Object.keys(squads)) squadCopy[sid] = Object.assign({}, squads[sid]);
    entries.push({ kind, state: stateCopy, squads: squadCopy });
  }

  function depth() {
    return entries.length;
  }

  function replay(steps) {
    if (steps < 1 || steps > entries.length) return undefined;
    const index = entries.length - steps;
    const entry = entries[index];
    entries.splice(index);
    return entry;
  }

  return { clear, record, depth, replay };
}

module.exports = { createJournal };
