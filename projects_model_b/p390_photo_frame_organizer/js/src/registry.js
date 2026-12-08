// Closure-based indexed repository with deterministic ordering and snapshots.

const { cloneFrame } = require("./domain");

function compareIds(left, right) {
  if (left < right) return -1;
  if (left > right) return 1;
  return 0;
}

function createRegistry() {
  const frames = new Map();
  return {
    contains(id) {
      return frames.has(id);
    },
    get(id) {
      return frames.get(id);
    },
    put(frame) {
      frames.set(frame.id, frame);
    },
    remove(id) {
      frames.delete(id);
    },
    count() {
      return frames.size;
    },
    ordered() {
      return Array.from(frames.keys()).sort(compareIds).map((id) => frames.get(id));
    },
    aggregate() {
      const counts = { active: 0, retired: 0 };
      for (const frame of frames.values()) counts[frame.status] += 1;
      return counts;
    },
    snapshot() {
      return this.ordered().map((frame) => cloneFrame(frame));
    },
    restore(snapshot) {
      frames.clear();
      for (const frame of snapshot) frames.set(frame.id, cloneFrame(frame));
    },
  };
}

module.exports = { createRegistry, compareIds };
