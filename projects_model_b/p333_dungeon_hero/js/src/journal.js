// Per-hero pre-action snapshots and replay bookkeeping.

const { copyHero } = require("./domain");

const MAX_HISTORY = 512;

function createJournal() {
  const entries = new Map();
  let recorded = 0;

  function record(hero) {
    if (!entries.has(hero.id)) {
      entries.set(hero.id, []);
    }
    const bucket = entries.get(hero.id);
    bucket.push(copyHero(hero));
    if (bucket.length > MAX_HISTORY) {
      bucket.shift();
    }
    recorded += 1;
  }

  function depth(heroId) {
    return entries.has(heroId) ? entries.get(heroId).length : 0;
  }

  function replay(heroId, steps) {
    const bucket = entries.get(heroId) || [];
    if (steps <= 0 || steps > bucket.length) {
      return null;
    }
    const index = bucket.length - steps;
    const snapshot = copyHero(bucket[index]);
    bucket.length = index;
    return snapshot;
  }

  function clear(heroId) {
    entries.delete(heroId);
  }

  function recordedCount() {
    return recorded;
  }

  return { clear, depth, record, recordedCount, replay };
}

module.exports = { createJournal };
