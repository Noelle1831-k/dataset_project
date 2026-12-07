'use strict';

const { LIMIT, isName } = require('./parser');

class Store {
  constructor() {
    this.values = new Map();
    this.revision = 0;
  }

  has(name) {
    return this.values.has(name);
  }

  get(name) {
    const value = this.values.get(name);
    return value === undefined ? null : value;
  }

  put(name, value) {
    if (!isName(name)) {
      return false;
    }
    if (value > LIMIT || value < -LIMIT) {
      return false;
    }
    this.values.set(name, value);
    this.revision += 1;
    return true;
  }

  remove(name) {
    if (!this.values.has(name)) {
      return false;
    }
    this.values.delete(name);
    this.revision += 1;
    return true;
  }

  count() {
    return this.values.size;
  }

  names() {
    const out = [];
    this.values.forEach((value, name) => {
      out.push(name);
    });
    out.sort();
    return out;
  }

  items() {
    return this.names().map((name) => [name, this.values.get(name)]);
  }

  total() {
    let acc = 0;
    for (const name of this.names()) {
      acc += this.values.get(name);
    }
    return acc;
  }
}

module.exports = { Store };
