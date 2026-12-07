"use strict";

const DEFAULT_LIMIT = 8192;

function createEntry(op, cam, extra) {
  const base = {
    op,
    cam,
    zone: "",
    fps: 0,
    conf: 0,
    obs: 0,
    cls: "",
    count: 0,
    dwell: 0,
    motion: 0,
  };
  return Object.assign(base, extra || {});
}

function createJournal(limit = DEFAULT_LIMIT) {
  const entries = [];

  function record(entry) {
    if (entries.length >= limit) {
      return false;
    }
    entries.push(entry);
    return true;
  }

  function available() {
    return entries.length;
  }

  function dropLast(n) {
    if (n <= 0 || n > entries.length) {
      return false;
    }
    entries.splice(entries.length - n, n);
    return true;
  }

  function replay(registry, applyRecord) {
    registry.reset();
    let applied = 0;
    while (applied < entries.length) {
      applyRecord(registry, entries[applied]);
      applied += 1;
    }
    return applied;
  }

  return { record, available, dropLast, replay };
}

module.exports = { createEntry, createJournal };
