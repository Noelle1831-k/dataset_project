"use strict";

function createRegistry() {
  const documents = new Map();
  const languageCounts = { py: 0, js: 0, cpp: 0, c: 0 };

  function add(record) {
    if (documents.has(record.ident)) throw new Error("exists");
    documents.set(record.ident, record);
    languageCounts[record.lang] += 1;
    return record;
  }

  function put(record) {
    const previous = documents.get(record.ident);
    if (previous && previous.lang !== record.lang) {
      languageCounts[previous.lang] -= 1;
      languageCounts[record.lang] += 1;
    }
    if (!previous) languageCounts[record.lang] += 1;
    documents.set(record.ident, record);
    return record;
  }

  function get(ident) {
    const record = documents.get(ident);
    if (!record) throw new Error("missing");
    return record;
  }

  function find(ident) {
    return documents.get(ident);
  }

  function remove(ident) {
    const record = get(ident);
    documents.delete(ident);
    languageCounts[record.lang] -= 1;
    return record;
  }

  function all() {
    return Array.from(documents.values());
  }

  function size() {
    return documents.size;
  }

  function counts() {
    return { ...languageCounts };
  }

  return { add, put, get, find, remove, all, size, counts };
}

module.exports = { createRegistry };
