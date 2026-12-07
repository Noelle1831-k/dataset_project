"use strict";

function bySequence(left, right) {
  return left.seq - right.seq;
}

function createRegistry() {
  const items = new Map();
  let nextSequence = 0;

  function allocateSeq() {
    nextSequence += 1;
    return nextSequence;
  }

  function count() {
    return items.size;
  }

  function contains(conceptId) {
    return items.has(conceptId);
  }

  function add(concept) {
    if (items.has(concept.conceptId)) {
      const error = new Error("EXISTS");
      error.code = "EXISTS";
      throw error;
    }
    items.set(concept.conceptId, concept);
  }

  function put(concept) {
    items.set(concept.conceptId, concept);
  }

  function get(conceptId) {
    return items.get(conceptId);
  }

  function remove(conceptId) {
    const current = items.get(conceptId);
    if (current === undefined) return null;
    items.delete(conceptId);
    return current;
  }

  function allItems() {
    return Array.from(items.values()).sort(bySequence);
  }

  function fieldCount() {
    return new Set(Array.from(items.values(), (item) => item.fieldName)).size;
  }

  function snapshot() {
    return Array.from(items.values());
  }

  return {
    allocateSeq, count, contains, add, put, get, remove,
    allItems, fieldCount, snapshot,
  };
}

module.exports = { createRegistry };
