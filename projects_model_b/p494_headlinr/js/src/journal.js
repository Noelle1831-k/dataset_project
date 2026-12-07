"use strict";

function createJournal() {
  const entries = [];

  function capture(registry, preferences) {
    entries.push({ state: registry.snapshot(), preferences: { ...preferences } });
    if (entries.length > 4096) {
      entries.shift();
    }
  }

  function rollback(count, registry, preferences) {
    let applied = 0;
    while (applied < count && entries.length > 0) {
      const entry = entries.pop();
      registry.restore(entry.state);
      for (const key of Object.keys(preferences)) {
        delete preferences[key];
      }
      Object.assign(preferences, entry.preferences);
      applied += 1;
    }
    return applied;
  }

  function depth() {
    return entries.length;
  }

  return { capture, rollback, depth };
}

module.exports = { createJournal };
