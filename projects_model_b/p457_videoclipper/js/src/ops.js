"use strict";

const { buildClip, clipLength, isLong } = require("./domain");
const { createJournal } = require("./journal");
const { createRegistry } = require("./registry");

function createOperations(registry, journal) {
  function commit(clip) {
    registry.put(clip);
    return journal.commit(registry.snapshot());
  }

  function register(id, source, startMs, endMs, priority, scoreBp) {
    const built = buildClip(id, source, startMs, endMs, priority, scoreBp);
    if (built.error !== undefined) return ["ERR " + built.error];
    if (registry.has(id)) return ["ERR EXISTS"];
    const revision = commit(built.clip);
    const lines = [
      `OK REGISTER id=${id} rev=${revision} len=${clipLength(built.clip)}`,
    ];
    if (isLong(built.clip)) {
      lines.push(`ALERT LONG_CLIP id=${id} len=${clipLength(built.clip)}`);
    }
    return lines;
  }

  function update(id, startMs, endMs, priority, scoreBp) {
    const existing = registry.get(id);
    const source = existing === undefined ? "" : existing.source;
    const built = buildClip(id, source, startMs, endMs, priority, scoreBp);
    if (built.error !== undefined) return ["ERR " + built.error];
    if (existing === undefined) return ["ERR NOT_FOUND"];
    const revision = commit(built.clip);
    const lines = [
      `OK UPDATE id=${id} rev=${revision} len=${clipLength(built.clip)}`,
    ];
    if (isLong(built.clip)) {
      lines.push(`ALERT LONG_CLIP id=${id} len=${clipLength(built.clip)}`);
    }
    return lines;
  }

  function remove(id) {
    if (!registry.has(id)) return ["ERR NOT_FOUND"];
    registry.remove(id);
    const revision = journal.commit(registry.snapshot());
    return [`OK REMOVE id=${id} rev=${revision}`];
  }

  function rollback(target) {
    const selected = journal.rollback(target);
    if (selected === undefined) return ["ERR RANGE"];
    const count = registry.restore(selected);
    return [`OK ROLLBACK rev=${target} count=${count}`];
  }

  return {
    registry,
    getRevision: journal.revision,
    register,
    update,
    remove,
    rollback,
  };
}

function createEngine() {
  return createOperations(createRegistry(), createJournal());
}

module.exports = { createOperations, createEngine };
