'use strict';

function createJournal() {
  const entries = [];

  function size() {
    return entries.length;
  }

  function recordCreate(pid) {
    entries.push({ kind: 'create', pid, snap: null });
  }

  function recordMutation(pid, snap) {
    entries.push({ kind: 'mutation', pid, snap });
  }

  function tail(n) {
    if (n > entries.length) return [];
    return entries.slice(entries.length - n);
  }

  function undo(registry, n, restore) {
    for (let i = 0; i < n; i += 1) {
      const entry = entries.pop();
      const project = registry.get(entry.pid);
      if (entry.kind === 'create') {
        if (project !== undefined) registry.remove(entry.pid);
      } else if (project !== undefined && entry.snap !== null) {
        restore(project, entry.snap);
      }
    }
    return n;
  }

  function clear() {
    entries.length = 0;
  }

  return { size, recordCreate, recordMutation, tail, undo, clear };
}

module.exports = { createJournal };
