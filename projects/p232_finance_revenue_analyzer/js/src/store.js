"use strict";

const MAX_SOURCES = 2048;
const MAX_HISTORY = 4096;

class Store {
  constructor() {
    this.sources = new Map();
    this.order = [];
    this.history = [];
  }

  has(sid) {
    return this.sources.has(sid);
  }

  get(sid) {
    const source = this.sources.get(sid);
    if (source === undefined) {
      return null;
    }
    return source;
  }

  create(sid, category) {
    if (this.sources.has(sid)) {
      return false;
    }
    if (this.order.length >= MAX_SOURCES) {
      return false;
    }
    this.sources.set(sid, { id: sid, category: category, target: 0, total: 0, count: 0 });
    this.order.push(sid);
    return true;
  }

  remove(sid) {
    if (!this.sources.has(sid)) {
      return false;
    }
    this.sources.delete(sid);
    const index = this.order.indexOf(sid);
    if (index >= 0) {
      this.order.splice(index, 1);
    }
    return true;
  }

  ids() {
    return this.order.slice();
  }

  size() {
    return this.order.length;
  }

  push(record) {
    if (this.history.length >= MAX_HISTORY) {
      this.history.shift();
    }
    this.history.push(record);
  }

  pop() {
    if (this.history.length === 0) {
      return null;
    }
    return this.history.pop();
  }
}

function newStore() {
  return new Store();
}

function idList(store) {
  return store.ids();
}

module.exports = { MAX_SOURCES, MAX_HISTORY, Store, newStore, idList };
