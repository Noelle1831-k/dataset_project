"use strict";

const CAPACITY = 2048;

class Store {
  constructor(capacity = CAPACITY) {
    this.capacity = capacity;
    this.items = new Map();
  }

  count() {
    return this.items.size;
  }

  contains(itemId) {
    return this.items.has(itemId);
  }

  find(itemId) {
    return this.items.get(itemId);
  }

  insert(item) {
    if (this.items.size >= this.capacity) {
      return false;
    }
    this.items.set(item.id, item);
    return true;
  }

  replace(item) {
    this.items.set(item.id, item);
  }

  remove(itemId) {
    if (!this.items.has(itemId)) {
      return null;
    }
    const old = this.items.get(itemId);
    this.items.delete(itemId);
    return old;
  }
}

function makeItem(itemId, durationMs, quality, cuts) {
  return {
    id: itemId,
    duration_ms: durationMs,
    quality: quality,
    cuts: cuts,
    cut_ms: 0,
    transition_ms: 500,
    boost: 0,
    edits: 0,
  };
}

function copyItem(item) {
  if (item === null || item === undefined) {
    return null;
  }
  return { ...item };
}

function clamp(value, low, high) {
  if (value < low) {
    return low;
  }
  if (value > high) {
    return high;
  }
  return value;
}

module.exports = { CAPACITY, Store, makeItem, copyItem, clamp };
