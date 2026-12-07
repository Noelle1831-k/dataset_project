"use strict";

const { copyEntry } = require("./domain");

function createRegistry() {
  const entries = new Map();
  let revision = 0;
  return {
    add(entry) {
      entries.set(entry.ident, entry);
    },
    get(ident) {
      const entry = entries.get(ident);
      return entry === undefined ? null : entry;
    },
    contains(ident) {
      return entries.has(ident);
    },
    drop(ident) {
      entries.delete(ident);
    },
    replace(entry) {
      entries.set(entry.ident, entry);
    },
    restore(entry) {
      entries.set(entry.ident, copyEntry(entry));
    },
    bump() {
      revision += 1;
      return revision;
    },
    allEntries() {
      return Array.from(entries.values());
    },
    get revision() {
      return revision;
    },
  };
}

module.exports = { createRegistry };
