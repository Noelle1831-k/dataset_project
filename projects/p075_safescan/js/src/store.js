"use strict";

// Artifact registry, global counters and the bounded undo stack.

const DEFAULT_THRESHOLD = 60;
const MAX_HISTORY = 200;

class Store {
  constructor() {
    this.items = {};
    this.threshold = DEFAULT_THRESHOLD;
    this.alerts = 0;
    this.history = [];
  }

  newItem(itemId, kind, size, digest, severity) {
    return {
      id: itemId,
      kind: kind,
      size: size,
      hash: digest,
      severity: severity,
      score: 0,
      status: "NEW",
      tampered: 0,
      findings: 0,
      alerts: 0,
    };
  }

  put(item) {
    this.items[item.id] = item;
    return item;
  }

  get(itemId) {
    if (Object.prototype.hasOwnProperty.call(this.items, itemId)) {
      return this.items[itemId];
    }
    return null;
  }

  remove(itemId) {
    if (Object.prototype.hasOwnProperty.call(this.items, itemId)) {
      delete this.items[itemId];
      return true;
    }
    return false;
  }

  count() {
    return Object.keys(this.items).length;
  }

  sortedItems() {
    const keys = Object.keys(this.items).map((key) => Number(key));
    keys.sort((left, right) => left - right);
    const rows = [];
    for (const key of keys) {
      rows.push(this.items[key]);
    }
    return rows;
  }

  push(action, snapshot, extra) {
    this.history.push({ action, item: snapshot, extra });
    while (this.history.length > MAX_HISTORY) {
      this.history.shift();
    }
    return this.history.length;
  }

  tail() {
    if (this.history.length > 0) {
      return this.history[this.history.length - 1];
    }
    return null;
  }

  pop() {
    if (this.history.length === 0) {
      return null;
    }
    return this.history.pop();
  }
}

function cloneItem(item) {
  if (item === null || item === undefined) {
    return null;
  }
  const copy = {};
  for (const key of Object.keys(item)) {
    copy[key] = item[key];
  }
  return copy;
}

module.exports = { Store, cloneItem, DEFAULT_THRESHOLD, MAX_HISTORY };
