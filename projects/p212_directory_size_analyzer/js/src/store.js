"use strict";

const { MAX_DIRS } = require("./parser");

class Dir {
  constructor(id, name, size, owner, depth) {
    this.id = id;
    this.name = name;
    this.size = size;
    this.owner = owner;
    this.depth = depth;
  }

  clone() {
    return new Dir(this.id, this.name, this.size, this.owner, this.depth);
  }

  label() {
    return `${this.id} ${this.name} ${this.size} ${this.owner} ${this.depth}`;
  }
}

class Store {
  constructor() {
    this.records = new Map();
    this.order = [];
    this.capacity = MAX_DIRS;
  }

  count() {
    return this.records.size;
  }

  isFull() {
    return this.records.size >= this.capacity;
  }

  has(id) {
    return this.records.has(id);
  }

  find(id) {
    const record = this.records.get(id);
    if (record === undefined) {
      return null;
    }
    return record;
  }

  insert(record) {
    this.records.set(record.id, record);
    this.order.push(record.id);
  }

  drop(id) {
    const record = this.records.get(id);
    if (record === undefined) {
      return null;
    }
    this.records.delete(id);
    let position = 0;
    while (position < this.order.length) {
      if (this.order[position] === id) {
        this.order.splice(position, 1);
        break;
      }
      position += 1;
    }
    return record;
  }

  snapshot() {
    const rows = [];
    for (let i = 0; i < this.order.length; i += 1) {
      const record = this.records.get(this.order[i]);
      if (record !== undefined) {
        rows.push(record.clone());
      }
    }
    return rows;
  }

  ownerIndex(owner) {
    const rows = this.snapshot();
    return rows.filter((row) => row.owner === owner);
  }

  reset() {
    this.records = new Map();
    this.order = [];
  }
}

module.exports = { Dir, Store };
