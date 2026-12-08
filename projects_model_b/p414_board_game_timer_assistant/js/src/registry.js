"use strict";

const domain = require("./domain");

function compareIdent(a, b) {
  if (a.ident < b.ident) {
    return -1;
  }
  if (a.ident > b.ident) {
    return 1;
  }
  return 0;
}

function createRegistry() {
  const index = new Map();

  function add(timer) {
    if (index.has(timer.ident)) {
      return false;
    }
    index.set(timer.ident, timer);
    return true;
  }

  function get(ident) {
    const timer = index.get(ident);
    return timer === undefined ? null : timer;
  }

  function restoreEntry(ident, data) {
    if (data === null) {
      index.delete(ident);
      return;
    }
    index.set(ident, domain.restore(data));
  }

  function sortedItems() {
    const items = Array.from(index.values());
    items.sort(compareIdent);
    return items;
  }

  function size() {
    return index.size;
  }

  function counts() {
    const result = { ACTIVE: 0, PAUSED: 0, FINISHED: 0, alerts: 0 };
    for (const timer of index.values()) {
      result[timer.status] += 1;
      result.alerts += timer.alerts;
    }
    return result;
  }

  return { add, get, restoreEntry, sortedItems, size, counts };
}

module.exports = { compareIdent, createRegistry };
