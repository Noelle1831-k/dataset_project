"use strict";

const CAPACITY = 4096;
const STATUS_NAMES = ["OPEN", "TRIAGED", "MITIGATED", "CLOSED"];

function makeThreat(threatId, severity, confidence, source, status = 0) {
  return {
    id: threatId,
    severity,
    confidence,
    source,
    status,
  };
}

class Store {
  constructor() {
    this.items = [];
  }

  count() {
    return this.items.length;
  }

  full() {
    return this.items.length >= CAPACITY;
  }

  find(threatId) {
    for (const record of this.items) {
      if (record.id === threatId) {
        return record;
      }
    }
    return undefined;
  }

  indexOf(threatId) {
    for (let index = 0; index < this.items.length; index += 1) {
      if (this.items[index].id === threatId) {
        return index;
      }
    }
    return -1;
  }

  insert(record) {
    if (this.full() || this.find(record.id) !== undefined) {
      return false;
    }
    this.items.push(record);
    return true;
  }

  remove(threatId) {
    const index = this.indexOf(threatId);
    if (index < 0) {
      return undefined;
    }
    const record = this.items[index];
    this.items.splice(index, 1);
    return record;
  }

  replace(threatId, record) {
    const index = this.indexOf(threatId);
    if (index < 0) {
      return false;
    }
    this.items[index] = record;
    return true;
  }

  allIds() {
    return this.items.map((record) => record.id);
  }

  clear() {
    this.items = [];
  }
}

module.exports = { CAPACITY, STATUS_NAMES, makeThreat, Store };
