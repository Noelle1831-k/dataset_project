"use strict";

function createJournal() {
  const entries = [];

  function append(parsed) {
    entries.push({ cmd: parsed.cmd, args: parsed.args.slice() });
  }

  function size() {
    return entries.length;
  }

  function rollback(count) {
    if (count < 1 || count > entries.length) return null;
    entries.splice(entries.length - count, count);
    return entries.map((entry) => ({ cmd: entry.cmd, args: entry.args.slice() }));
  }

  function clear() {
    entries.length = 0;
  }

  return { append, size, rollback, clear };
}

module.exports = { createJournal };
