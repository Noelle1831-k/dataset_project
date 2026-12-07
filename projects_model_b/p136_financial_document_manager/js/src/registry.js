"use strict";

const { cloneDocument } = require("./domain");

function createRegistry() {
  const docs = new Map();

  function get(docId) {
    return docs.get(docId);
  }

  function contains(docId) {
    return docs.has(docId);
  }

  function insert(doc) {
    if (docs.has(doc.docId)) {
      return false;
    }
    docs.set(doc.docId, doc);
    return true;
  }

  function replace(doc) {
    if (!docs.has(doc.docId)) {
      return false;
    }
    docs.set(doc.docId, doc);
    return true;
  }

  function remove(docId) {
    return docs.delete(docId);
  }

  function records() {
    return Array.from(docs.values()).sort((left, right) =>
      left.docId < right.docId ? -1 : (left.docId > right.docId ? 1 : 0));
  }

  function snapshot() {
    return records().map((doc) => cloneDocument(doc));
  }

  function restore(state) {
    docs.clear();
    state.forEach((doc) => docs.set(doc.docId, cloneDocument(doc)));
  }

  function count() {
    return docs.size;
  }

  return { get, contains, insert, replace, remove, records, snapshot, restore, count };
}

module.exports = { createRegistry };
