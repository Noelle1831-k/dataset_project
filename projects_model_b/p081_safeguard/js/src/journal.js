"use strict";

const domain = require("./domain");

function createJournal() {
  const entries = [];
  let replays = 0;

  function record(devId, priorState) {
    entries.push({ devId, priorState });
    return entries.length;
  }

  function depth() {
    return entries.length;
  }

  function isEmpty() {
    return entries.length === 0;
  }

  function takeBack(steps) {
    const taken = [];
    for (let i = 0; i < steps; i += 1) {
      if (entries.length === 0) {
        break;
      }
      taken.push(entries.pop());
    }
    replays += 1;
    return taken;
  }

  return { record, depth, isEmpty, takeBack, replayCount: () => replays };
}

function replay(journal, registry, steps) {
  const taken = journal.takeBack(steps);
  for (let i = 0; i < taken.length; i += 1) {
    const entry = taken[i];
    if (entry.priorState === null) {
      registry.remove(entry.devId);
    } else {
      registry.restore(domain.fromState(entry.priorState));
    }
  }
  return taken.length;
}

module.exports = { createJournal, replay };
