"use strict";
// Indexed entity repository with aggregate counters and deep snapshots.

const { copyEntry } = require("./domain");

const MAX_ENTRIES = 256;

function createRegistry() {
  const items = new Map();

  function count() {
    return items.size;
  }

  function contains(entryId) {
    return items.has(entryId);
  }

  function get(entryId) {
    const entry = items.get(entryId);
    return entry === undefined ? null : entry;
  }

  function entries() {
    return Array.from(items.values());
  }

  function add(entry) {
    if (items.has(entry.entryId)) return "E_DUP";
    if (items.size >= MAX_ENTRIES) return "E_RANGE";
    items.set(entry.entryId, copyEntry(entry));
    return "OK";
  }

  function replace(entry) {
    if (!items.has(entry.entryId)) return "E_NOTFOUND";
    items.set(entry.entryId, copyEntry(entry));
    return "OK";
  }

  function remove(entryId) {
    if (!items.has(entryId)) return null;
    const entry = items.get(entryId);
    items.delete(entryId);
    return entry;
  }

  function snapshot() {
    const copy = new Map();
    for (const [key, entry] of items) copy.set(key, copyEntry(entry));
    return copy;
  }

  function restore(source) {
    items.clear();
    for (const [key, entry] of source) items.set(key, copyEntry(entry));
  }

  return { count, contains, get, entries, add, replace, remove, snapshot, restore };
}

module.exports = { MAX_ENTRIES, createRegistry };
