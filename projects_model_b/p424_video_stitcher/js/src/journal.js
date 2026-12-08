"use strict";
const MAX_JOURNAL = 256;

function createJournal() {
  const snapshots = [];
  const labels = [];
  function capture(registry, label) {
    if (snapshots.length === MAX_JOURNAL) {
      snapshots.shift();
      labels.shift();
    }
    const state = { clips: registry.getClips(), projects: registry.getProjects() };
    snapshots.push(JSON.parse(JSON.stringify(state)));
    labels.push(label);
  }
  function rollback(registry, steps) {
    if (steps < 1) return { text: null, error: "ERR ARG" };
    if (steps > snapshots.length) return { text: null, error: "ERR RANGE" };
    const target = snapshots[snapshots.length - steps];
    snapshots.splice(snapshots.length - steps, steps);
    labels.splice(labels.length - steps, steps);
    registry.restore(target);
    return {
      text: `OK ROLLBACK steps=${steps} remaining=${snapshots.length}`, error: null,
    };
  }
  return { capture, rollback, size: () => snapshots.length };
}

module.exports = { createJournal };
