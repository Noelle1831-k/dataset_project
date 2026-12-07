// Bounded undo log holding whole-registry snapshots.
const domain = require("./domain");

function createJournal(limit) {
  const capacity = limit || domain.JOURNAL_LIMIT;
  const frames = [];

  function depth() {
    return frames.length;
  }

  function push(snapshot) {
    frames.push(snapshot);
    while (frames.length > capacity) {
      frames.shift();
    }
    return frames.length;
  }

  function pop(count) {
    let restored = 0;
    let snapshot = null;
    while (restored < count && frames.length > 0) {
      snapshot = frames.pop();
      restored += 1;
    }
    return { snapshot, restored };
  }

  function clear() {
    frames.length = 0;
  }

  return { depth, push, pop, clear };
}

module.exports = { createJournal };
