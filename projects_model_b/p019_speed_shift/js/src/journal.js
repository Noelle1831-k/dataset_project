// Transaction journal with snapshot recording and reverse replay.
'use strict';

function snapshotEntrants(entrants) {
  const frozen = new Map();
  for (const [carId, row] of entrants.entries()) {
    frozen.set(carId, Object.assign({}, row));
  }
  return frozen;
}

function createJournal() {
  const entries = [];

  function record(raceId, carId, tick, entrants) {
    const entry = {
      race: raceId,
      car: carId,
      tick,
      entrants: snapshotEntrants(entrants),
    };
    entries.push(entry);
    return entry;
  }

  function depth() {
    return entries.length;
  }

  function peek(raceId) {
    for (let index = entries.length - 1; index >= 0; index -= 1) {
      if (entries[index].race === raceId) return entries[index];
    }
    return null;
  }

  function rewind(raceId) {
    for (let index = entries.length - 1; index >= 0; index -= 1) {
      if (entries[index].race === raceId) {
        const entry = entries[index];
        entries.splice(index, 1);
        return entry;
      }
    }
    return null;
  }

  function trim(raceId, keep) {
    let excess = 0;
    for (const entry of entries) {
      if (entry.race === raceId) excess += 1;
    }
    while (excess > keep) {
      for (let index = 0; index < entries.length; index += 1) {
        if (entries[index].race === raceId) {
          entries.splice(index, 1);
          excess -= 1;
          break;
        }
      }
    }
  }

  return { record, depth, peek, rewind, trim };
}

module.exports = { createJournal, snapshotEntrants };
