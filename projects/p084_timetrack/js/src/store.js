"use strict";

const MAX_ENTRIES = 4096;

class Entry {
  constructor(entryId, category, minutes) {
    this.entryId = entryId;
    this.category = category;
    this.minutes = minutes;
  }
}

class Store {
  constructor() {
    this.items = new Map();
  }

  find(entryId) {
    if (!this.items.has(entryId)) {
      return undefined;
    }
    return this.items.get(entryId);
  }

  contains(entryId) {
    return this.items.has(entryId);
  }

  count() {
    return this.items.size;
  }

  put(entryId, category, minutes) {
    if (!this.items.has(entryId) && this.items.size >= MAX_ENTRIES) {
      return false;
    }
    this.items.set(entryId, new Entry(entryId, category, minutes));
    return true;
  }

  remove(entryId) {
    if (!this.items.has(entryId)) {
      return false;
    }
    this.items.delete(entryId);
    return true;
  }

  entriesById() {
    const rows = [];
    for (const entry of this.items.values()) {
      rows.push(entry);
    }
    rows.sort((left, right) => {
      if (left.entryId < right.entryId) {
        return -1;
      }
      if (left.entryId > right.entryId) {
        return 1;
      }
      return 0;
    });
    return rows;
  }

  categories() {
    const names = new Set();
    for (const entry of this.items.values()) {
      names.add(entry.category);
    }
    return Array.from(names).sort();
  }

  totalMinutes() {
    let total = 0;
    for (const entry of this.items.values()) {
      total += entry.minutes;
    }
    return total;
  }
}

module.exports = { MAX_ENTRIES, Entry, Store };
