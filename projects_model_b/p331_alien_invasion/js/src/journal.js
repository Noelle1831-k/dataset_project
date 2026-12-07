"use strict";
// Complete pre-mutation frames for explicit rollback.

function cloneState(state) {
  return JSON.parse(JSON.stringify(state));
}

function createJournal() {
  return { frames: [] };
}

function recordFrame(journal, state) {
  journal.frames.push(cloneState(state));
}

function availableFrames(journal) {
  return journal.frames.length;
}

function rollbackFrames(journal, steps) {
  if (steps < 1 || steps > journal.frames.length) return null;
  const restored = cloneState(journal.frames[journal.frames.length - steps]);
  journal.frames.splice(journal.frames.length - steps, steps);
  return restored;
}

module.exports = { createJournal, recordFrame, availableFrames, rollbackFrames };
