"use strict";

const MAX_HISTORY = 1024;

function createJournal() {
  const entries = [];

  function record(action, storyId, before, after) {
    if (entries.length >= MAX_HISTORY) entries.shift();
    entries.push({ action, story_id: storyId, before, after });
  }

  function undo(registry, count) {
    if (count < 1 || count > entries.length) return false;
    for (let i = 0; i < count; i += 1) {
      const entry = entries.pop();
      if (entry.before === null) {
        registry.remove(entry.story_id);
      } else {
        registry.restore(entry.before);
      }
    }
    return true;
  }

  function size() {
    return entries.length;
  }

  return { record, undo, size };
}

module.exports = { createJournal, MAX_HISTORY };
