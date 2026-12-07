"use strict";

const { DIMS } = require("./parser");

const BUILTINS = [
  ["metre", "length", 10000, 0],
  ["kilometre", "length", 10000000, 0],
  ["centimetre", "length", 100, 0],
  ["inch", "length", 2540, 0],
  ["foot", "length", 3048, 0],
  ["gram", "mass", 10000, 0],
  ["kilogram", "mass", 10000000, 0],
  ["pound", "mass", 45360, 0],
  ["litre", "volume", 10000, 0],
  ["gallon", "volume", 37850, 0],
  ["celsius", "temp", 10000, 0],
  ["fahrenheit", "temp", 5556, 0],
  ["second", "time", 10000, 0],
  ["minute", "time", 600000, 0],
  ["hour", "time", 36000000, 0],
];

class Store {
  constructor() {
    this.units = new Map();
    this.order = [];
    this.seed();
  }

  seed() {
    for (const row of BUILTINS) {
      this.insert(row[0], row[1], row[2], row[3], true);
    }
  }

  get(name) {
    const rec = this.units.get(name);
    if (rec === undefined) {
      return null;
    }
    return rec;
  }

  exists(name) {
    return this.units.has(name);
  }

  isBuiltin(name) {
    const rec = this.get(name);
    if (rec === null) {
      return false;
    }
    return rec.builtin;
  }

  insert(name, dim, factor, offset, builtin) {
    this.units.set(name, {
      name: name,
      dim: dim,
      factor: factor,
      offset: offset,
      builtin: builtin === true,
    });
    this.order.push(name);
  }

  delete(name) {
    const rec = this.get(name);
    if (rec === null) {
      return null;
    }
    this.units.delete(name);
    const kept = [];
    for (const item of this.order) {
      if (item !== name) {
        kept.push(item);
      }
    }
    this.order = kept;
    return rec;
  }

  allUnits() {
    const result = [];
    for (const name of this.order) {
      const rec = this.get(name);
      if (rec !== null) {
        result.push(rec);
      }
    }
    return result;
  }

  dimUnits(dim) {
    const result = [];
    for (const rec of this.allUnits()) {
      if (rec.dim === dim) {
        result.push(rec);
      }
    }
    return result;
  }

  dimCount() {
    const seen = {};
    let total = 0;
    for (const rec of this.allUnits()) {
      if (seen[rec.dim] === undefined) {
        seen[rec.dim] = 1;
        total += 1;
      }
    }
    return total;
  }
}

const DIM_LIST = DIMS;

module.exports = { Store, BUILTINS, DIM_LIST };
