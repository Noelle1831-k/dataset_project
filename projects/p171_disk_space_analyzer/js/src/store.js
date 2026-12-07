"use strict";

const CAPACITY = 500;
const HISTORY_LIMIT = 2000;

class Entry {
  constructor(eid, name, size, folder) {
    this.eid = eid;
    this.name = name;
    this.size = size;
    this.folder = folder;
  }
}

class Store {
  constructor() {
    this.entries = new Map();
    this.order = [];
    this.keys = new Map();
    this.nextId = 1;
    this.touched = 0;
  }

  count() {
    return this.order.length;
  }

  isFull() {
    return this.order.length >= CAPACITY;
  }

  keyFor(name, folder) {
    return folder + "/" + name;
  }

  hasKey(name, folder) {
    return this.keys.has(this.keyFor(name, folder));
  }

  allocateId() {
    const eid = this.nextId;
    this.nextId = eid + 1;
    return eid;
  }

  insert(entry) {
    this.entries.set(entry.eid, entry);
    this.order.push(entry.eid);
    this.keys.set(this.keyFor(entry.name, entry.folder), entry.eid);
    this.touched += 1;
    return entry;
  }

  create(name, size, folder) {
    const eid = this.allocateId();
    return this.insert(new Entry(eid, name, size, folder));
  }

  get(eid) {
    return this.entries.get(eid) || null;
  }

  remove(eid) {
    const entry = this.entries.get(eid);
    if (!entry) {
      return null;
    }
    this.entries.delete(eid);
    const index = this.order.indexOf(eid);
    if (index >= 0) {
      this.order.splice(index, 1);
    }
    this.keys.delete(this.keyFor(entry.name, entry.folder));
    this.touched += 1;
    return entry;
  }

  restore(entry) {
    if (this.hasKey(entry.name, entry.folder)) {
      return null;
    }
    return this.insert(entry);
  }

  setSize(eid, size) {
    const entry = this.get(eid);
    if (!entry) {
      return null;
    }
    entry.size = size;
    this.touched += 1;
    return entry;
  }

  reclaim(eid) {
    if (this.nextId === eid + 1) {
      this.nextId = eid;
    }
  }

  live() {
    const rows = [];
    for (const eid of this.order) {
      const entry = this.entries.get(eid);
      if (entry) {
        rows.push(entry);
      }
    }
    return rows;
  }
}

module.exports = { CAPACITY, HISTORY_LIMIT, Entry, Store };
