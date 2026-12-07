"use strict";

const { MAX_JOURNAL } = require("./domain");

function createJournal(capacity) {
  const limit = capacity === undefined ? MAX_JOURNAL : capacity;
  const entries = [];

  function push(entry) {
    if (entries.length >= limit) {
      entries.shift();
    }
    entries.push(entry);
  }

  function depth() {
    return entries.length;
  }

  function popLast() {
    if (entries.length === 0) {
      return null;
    }
    return entries.pop();
  }

  function isEmpty() {
    return entries.length === 0;
  }

  function lastKind() {
    if (entries.length === 0) {
      return null;
    }
    return entries[entries.length - 1].kind;
  }

  return {
    capacity: limit,
    push: push,
    depth: depth,
    popLast: popLast,
    isEmpty: isEmpty,
    lastKind: lastKind,
  };
}

module.exports = { createJournal };
