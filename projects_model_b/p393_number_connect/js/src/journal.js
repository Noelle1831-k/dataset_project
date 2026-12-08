"use strict";
// Bounded snapshot journal used to replay undo requests.
const MAX_DEPTH = 512;

function createJournal() {
  const journal = {
    frames: [],
    clear() {
      journal.frames = [];
    },
    size() {
      return journal.frames.length;
    },
    record(snapshot) {
      journal.frames.push(snapshot);
      if (journal.frames.length > MAX_DEPTH) {
        journal.frames = journal.frames.slice(journal.frames.length - MAX_DEPTH);
      }
    },
    replay(count) {
      if (!journal.frames.length) return null;
      const take = Math.min(count, journal.frames.length);
      const target = journal.frames[journal.frames.length - take];
      journal.frames = journal.frames.slice(0, journal.frames.length - take);
      return target;
    },
    peek() {
      if (!journal.frames.length) return null;
      return journal.frames[journal.frames.length - 1];
    },
  };
  return journal;
}

module.exports = { createJournal, MAX_DEPTH };
