"use strict";

// Transaction journal: pre-mutation snapshots and inverse replay.

const domain = require("./domain");

function createJournal() {
  const entries = [];

  function record(vid, before) {
    entries.push({ vid, before });
  }

  function remaining() {
    return entries.length;
  }

  function replay(limit, repo) {
    let restored = 0;
    while (restored < limit && entries.length > 0) {
      const entry = entries.pop();
      if (entry.before === null || entry.before === undefined) {
        repo.drop(entry.vid);
      } else {
        repo.replace(domain.cloneVehicle(entry.before));
      }
      restored += 1;
    }
    return restored;
  }

  return { record, remaining, replay };
}

module.exports = { createJournal };
