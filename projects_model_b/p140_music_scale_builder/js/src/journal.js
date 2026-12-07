// Snapshot journal and rollback replay factory.
"use strict";

const { restoreScale } = require("./domain");

function createJournal() {
  const histories = new Map();
  let records = 0;
  let replays = 0;

  function record(sid, snapshot) {
    if (!histories.has(sid)) {
      histories.set(sid, []);
    }
    histories.get(sid).push(snapshot.map((entry) => [entry[0], entry[1]]));
    records += 1;
  }

  function depth(sid) {
    const frames = histories.get(sid);
    return frames === undefined ? 0 : frames.length;
  }

  function rollback(scale) {
    const frames = histories.get(scale.sid);
    if (frames === undefined || frames.length === 0) {
      return null;
    }
    const snapshot = frames.pop();
    restoreScale(scale, snapshot);
    replays += 1;
    return scale.pitches.size;
  }

  function discard(sid) {
    if (histories.has(sid)) {
      histories.set(sid, []);
    }
  }

  function totalFrames() {
    let total = 0;
    for (const frames of histories.values()) {
      total += frames.length;
    }
    return total;
  }

  return { record, depth, rollback, discard, totalFrames, records: () => records, replays: () => replays };
}

module.exports = { createJournal };
