"use strict";

function createRegistry() {
  const clips = new Map();
  const counters = { adds: 0, marks: 0, deletes: 0, rollbacks: 0 };

  return {
    add(clip) {
      if (clips.has(clip.clipId)) {
        return false;
      }
      clips.set(clip.clipId, clip);
      counters.adds += 1;
      return true;
    },
    get(clipId) {
      return clips.has(clipId) ? clips.get(clipId) : null;
    },
    remove(clipId) {
      if (!clips.has(clipId)) {
        return false;
      }
      clips.delete(clipId);
      counters.deletes += 1;
      return true;
    },
    size() {
      return clips.size;
    },
    ids() {
      return Array.from(clips.keys());
    },
    totalMarks() {
      let total = 0;
      clips.forEach((clip) => {
        total += clip.markCount;
      });
      return total;
    },
    note(event) {
      if (Object.prototype.hasOwnProperty.call(counters, event)) {
        counters[event] += 1;
      }
    },
    snapshotCounters() {
      return Object.assign({}, counters);
    },
  };
}

module.exports = { createRegistry };
