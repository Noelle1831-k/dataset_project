"use strict";

const KINDS = ["process", "file", "log"];

function createItem(id, kind, risk, name) {
  return { id: id, kind: kind, risk: risk, obs: 0, status: "open", name: name };
}

class Store {
  constructor() {
    this.items = Object.create(null);
  }

  size() {
    return Object.keys(this.items).length;
  }

  get(id) {
    if (id in this.items) {
      return this.items[id];
    }
    return undefined;
  }

  insert(item) {
    this.items[item.id] = item;
  }

  erase(id) {
    if (id in this.items) {
      delete this.items[id];
      return true;
    }
    return false;
  }

  orderedIds() {
    return Object.keys(this.items).sort();
  }

  select(status) {
    const rows = [];
    const keys = this.orderedIds();
    for (let i = 0; i < keys.length; i += 1) {
      const item = this.items[keys[i]];
      if (status === "ALL" || item.status === status) {
        rows.push(item);
      }
    }
    return rows;
  }

  active() {
    const rows = [];
    const keys = this.orderedIds();
    for (let i = 0; i < keys.length; i += 1) {
      const item = this.items[keys[i]];
      if (item.status !== "removed") {
        rows.push(item);
      }
    }
    return rows;
  }

  counts() {
    const tally = { open: 0, quarantined: 0, removed: 0 };
    const keys = this.orderedIds();
    for (let i = 0; i < keys.length; i += 1) {
      tally[this.items[keys[i]].status] += 1;
    }
    return tally;
  }
}

module.exports = { KINDS, createItem, Store };
