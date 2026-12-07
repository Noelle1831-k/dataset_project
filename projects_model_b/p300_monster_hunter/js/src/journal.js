"use strict";

const { protocolError } = require("./lexer");

function createJournal() {
  let entries = [];

  return {
    record(hunter, kind, scoreDelta = 0) {
      entries.push({
        hunterId: hunter.id,
        kind,
        delta: scoreDelta,
        snapshot: { ...hunter },
      });
    },
    countFor(hunterId) {
      return entries.reduce(
        (count, entry) => count + (entry.hunterId === hunterId ? 1 : 0),
        0,
      );
    },
    rollback(hunter, steps) {
      const matches = [];
      entries.forEach((entry, index) => {
        if (entry.hunterId === hunter.id) {
          matches.push(index);
        }
      });
      if (matches.length === 0) {
        throw protocolError("NO_HISTORY");
      }
      const actual = Math.min(steps, matches.length);
      const target = matches[matches.length - actual];
      const snapshot = entries[target].snapshot;
      for (const key of Object.keys(hunter)) {
        delete hunter[key];
      }
      Object.assign(hunter, snapshot);
      const hunterId = hunter.id;
      const kept = [];
      let removed = 0;
      entries.forEach((entry, index) => {
        if (index >= target && entry.hunterId === hunterId) {
          removed += 1;
        } else {
          kept.push(entry);
        }
      });
      entries = kept;
      return { actual, removed };
    },
    scoreGains(hunterId = null) {
      return entries
        .filter((entry) => entry.kind === "HUNT")
        .filter((entry) => hunterId === null || entry.hunterId === hunterId)
        .map((entry) => entry.delta);
    },
  };
}

module.exports = { createJournal };
