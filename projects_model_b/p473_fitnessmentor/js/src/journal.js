// LIFO transaction journal with clone snapshots and rollback replay.
const { cloneProfile } = require("./domain");

function createJournal() {
  const entries = [];

  function recordProfile(profile, user) {
    const entry = { kind: "profile", user, value: cloneProfile(profile) };
    entries.push(entry);
    return entry;
  }

  function recordLibrary(count) {
    const entry = { kind: "library", count };
    entries.push(entry);
    return entry;
  }

  function depth() {
    return entries.length;
  }

  function rollback(registry, steps) {
    let restored = 0;
    while (restored < steps && entries.length > 0) {
      const entry = entries.pop();
      if (entry.kind === "library") {
        registry.truncateExercises(entry.count);
      } else if (entry.kind === "profile") {
        if (entry.value === null) {
          registry.removeProfile(entry.user);
        } else {
          registry.upsertProfile(cloneProfile(entry.value));
        }
      }
      restored += 1;
    }
    return restored;
  }

  return { recordProfile, recordLibrary, depth, rollback };
}

module.exports = { createJournal };
