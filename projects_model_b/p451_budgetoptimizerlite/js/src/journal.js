"use strict";

const domain = require("./domain");

function createJournal(capacity) {
  const cap = capacity === undefined ? 256 : capacity;
  let frames = [];

  function record(envelopes, alerts) {
    while (frames.length >= cap) {
      frames.shift();
    }
    frames.push(domain.snapshotOf(envelopes, alerts));
  }

  function depth() {
    return frames.length;
  }

  function reset() {
    frames = [];
  }

  function rollback(steps) {
    if (steps < 1 || steps > frames.length) {
      return { ok: false, envelopes: [], alerts: 0, depth: frames.length };
    }
    const target = frames.length - steps;
    const snap = frames[target];
    frames = frames.slice(0, target);
    const restored = domain.restoreSnapshot(snap);
    return {
      ok: true,
      envelopes: restored.envelopes,
      alerts: restored.alerts,
      depth: frames.length,
    };
  }

  return { record, depth, reset, rollback };
}

module.exports = { createJournal };
