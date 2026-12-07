"use strict";

class Store {
  constructor() {
    this.records = new Map();
  }

  add(record) {
    this.records.set(record.id, record);
  }

  get(id) {
    return this.records.get(id);
  }

  remove(id) {
    const record = this.records.get(id);
    this.records.delete(id);
    return record;
  }

  size() {
    return this.records.size;
  }

  ids() {
    return Array.from(this.records.keys()).sort((a, b) => a - b);
  }

  allRecords() {
    return this.ids().map((id) => this.records.get(id));
  }

  snapshot() {
    const clone = new Map();
    for (const [id, record] of this.records.entries()) {
      clone.set(id, copyRecord(record));
    }
    return clone;
  }

  restore(snapshot) {
    this.records = new Map();
    for (const [id, record] of snapshot.entries()) {
      this.records.set(id, copyRecord(record));
    }
  }
}

function copyRecord(record) {
  return {
    id: record.id,
    name: record.name,
    score: record.score,
    city: record.city,
    active: record.active,
  };
}

module.exports = { Store, copyRecord };
