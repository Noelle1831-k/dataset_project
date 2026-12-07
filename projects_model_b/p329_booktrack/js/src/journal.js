"use strict";

function createJournal() {
  const records = [];

  function recordProfile(user, old) {
    records.push({ kind: "profile", user, profile: old || null, entry: null });
  }

  function recordEntry(kind, old, current) {
    const snapshot = old || current;
    records.push({ kind, user: snapshot.user, profile: null, entry: snapshot });
  }

  function undo(repository) {
    if (records.length === 0) return false;
    const change = records.pop();
    if (change.kind === "profile") {
      if (change.profile === null) repository.removeProfile(change.user);
      else repository.putProfile(change.profile);
    } else if (change.kind === "add") {
      repository.removeEntry(change.entry.user, change.entry.book);
    } else {
      repository.putEntry(change.entry);
    }
    return true;
  }

  return { records, recordProfile, recordEntry, undo };
}

module.exports = { createJournal };
