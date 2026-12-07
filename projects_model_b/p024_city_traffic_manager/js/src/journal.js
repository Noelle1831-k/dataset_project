"use strict";

const MAX_ENTRIES = 256;

function createJournal() {
  let entries = [];

  function clear() {
    entries = [];
  }

  function append(entry) {
    entries.push(entry);
    if (entries.length > MAX_ENTRIES) entries.shift();
  }

  function recordAdd(ident) {
    append({ op: "add", ident, asset: undefined });
  }

  function recordUpdate(asset) {
    append({ op: "update", ident: asset.ident, asset: { ...asset } });
  }

  function recordRemove(asset) {
    append({ op: "remove", ident: asset.ident, asset: { ...asset } });
  }

  function popLast(count) {
    if (!Number.isInteger(count) || count < 1 || count > entries.length) return null;
    const taken = entries.slice(entries.length - count);
    entries.splice(entries.length - count, count);
    return taken;
  }

  function size() {
    return entries.length;
  }

  return { clear, recordAdd, recordUpdate, recordRemove, popLast, size };
}

module.exports = { createJournal };
