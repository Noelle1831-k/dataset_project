"use strict";

function createRegistry() {
  const docs = new Map();

  function add(doc) {
    if (docs.has(doc.docId)) {
      return false;
    }
    docs.set(doc.docId, doc);
    return true;
  }

  function get(docId) {
    return docs.get(docId);
  }

  function remove(docId) {
    if (!docs.has(docId)) {
      return false;
    }
    docs.delete(docId);
    return true;
  }

  function ordered() {
    return Array.from(docs.keys()).sort().map((key) => docs.get(key));
  }

  function size() {
    return docs.size;
  }

  function activeCount() {
    let total = 0;
    for (const doc of docs.values()) {
      if (doc.status === "active") {
        total += 1;
      }
    }
    return total;
  }

  function archivedCount() {
    return size() - activeCount();
  }

  return { add, get, remove, ordered, size, activeCount, archivedCount };
}

module.exports = { createRegistry };
