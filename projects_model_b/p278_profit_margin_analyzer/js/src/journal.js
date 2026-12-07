"use strict";

function createJournal() {
  const entries = [];

  function size() {
    return entries.length;
  }

  function recordRegister(entity) {
    entries.push({ kind: "register", old: null, next: entity });
  }

  function recordUpdate(oldEntity, nextEntity) {
    entries.push({ kind: "update", old: oldEntity, next: nextEntity });
  }

  function recordRemove(entity) {
    entries.push({ kind: "remove", old: entity, next: null });
  }

  function rollback(registry, steps) {
    if (steps <= 0 || steps > entries.length) {
      return { ok: false, error: "ERR ROLLBACK" };
    }
    const start = entries.length - steps;
    for (let index = entries.length - 1; index >= start; index -= 1) {
      const entry = entries[index];
      if (entry.kind === "register") {
        if (!registry.remove(entry.next.id)) {
          return { ok: false, error: "ERR ROLLBACK" };
        }
      } else if (entry.kind === "update") {
        if (!registry.replace(entry.old)) {
          return { ok: false, error: "ERR ROLLBACK" };
        }
      } else if (!registry.add(entry.old)) {
        return { ok: false, error: "ERR ROLLBACK" };
      }
    }
    entries.length = start;
    return { ok: true, error: null };
  }

  return { size, recordRegister, recordUpdate, recordRemove, rollback };
}

module.exports = { createJournal };
