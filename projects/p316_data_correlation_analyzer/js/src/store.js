"use strict";

const syntax = require("./parser.js");

class Variable {
  constructor(name, group) {
    this.name = name;
    this.group = group;
    this.samples = [];
  }

  count() {
    return this.samples.length;
  }

  findSample(index) {
    for (let pos = 0; pos < this.samples.length; pos += 1) {
      if (this.samples[pos][0] === index) {
        return pos;
      }
    }
    return -1;
  }

  putSample(index, value) {
    const pos = this.findSample(index);
    if (pos >= 0) {
      this.samples[pos][1] = value;
      return true;
    }
    if (this.samples.length >= syntax.SAMPLE_CAP) {
      return false;
    }
    this.samples.push([index, value]);
    this.sortSamples();
    return true;
  }

  dropSample(index) {
    const pos = this.findSample(index);
    if (pos < 0) {
      return false;
    }
    this.samples.splice(pos, 1);
    return true;
  }

  sortSamples() {
    this.samples.sort((left, right) => left[0] - right[0]);
  }

  valueMap() {
    const table = new Map();
    for (let pos = 0; pos < this.samples.length; pos += 1) {
      table.set(this.samples[pos][0], this.samples[pos][1]);
    }
    return table;
  }

  sums() {
    let total = 0;
    let squares = 0;
    for (let pos = 0; pos < this.samples.length; pos += 1) {
      const value = this.samples[pos][1];
      total += value;
      squares += value * value;
    }
    return [total, squares];
  }

  meanMilli() {
    const n = this.samples.length;
    if (n === 0) {
      return 0;
    }
    const totals = this.sums();
    const magnitude = Math.abs(totals[0]) * 1000;
    let rounded = Math.floor((2 * magnitude + n) / (2 * n));
    if (totals[0] < 0) {
      rounded = -rounded;
    }
    return rounded;
  }

  varNum() {
    const totals = this.sums();
    const n = this.samples.length;
    return n * totals[1] - totals[0] * totals[0];
  }
}

class Store {
  constructor() {
    this.variables = [];
  }

  lookup(name) {
    for (let pos = 0; pos < this.variables.length; pos += 1) {
      if (this.variables[pos].name === name) {
        return this.variables[pos];
      }
    }
    return null;
  }

  create(name, group) {
    if (!syntax.isName(name) || !syntax.isName(group)) {
      return null;
    }
    if (this.lookup(name) !== null) {
      return null;
    }
    const variable = new Variable(name, group);
    this.variables.push(variable);
    return variable;
  }

  removeSample(name, index) {
    const variable = this.lookup(name);
    if (variable === null) {
      return null;
    }
    if (!variable.dropSample(index)) {
      return null;
    }
    return variable;
  }

  ordered() {
    const copy = this.variables.slice();
    copy.sort((left, right) => {
      if (left.name < right.name) {
        return -1;
      }
      if (left.name > right.name) {
        return 1;
      }
      return 0;
    });
    return copy;
  }

  groups() {
    const known = [];
    for (let pos = 0; pos < this.variables.length; pos += 1) {
      const group = this.variables[pos].group;
      if (known.indexOf(group) < 0) {
        known.push(group);
      }
    }
    known.sort();
    return known;
  }

  totalSamples() {
    let total = 0;
    for (let pos = 0; pos < this.variables.length; pos += 1) {
      total += this.variables[pos].count();
    }
    return total;
  }

  snapshot() {
    const copy = new Store();
    for (let pos = 0; pos < this.variables.length; pos += 1) {
      const source = this.variables[pos];
      const clone = new Variable(source.name, source.group);
      for (let inner = 0; inner < source.samples.length; inner += 1) {
        clone.samples.push([source.samples[inner][0], source.samples[inner][1]]);
      }
      copy.variables.push(clone);
    }
    return copy;
  }

  restore(snapshot) {
    this.variables = [];
    for (let pos = 0; pos < snapshot.variables.length; pos += 1) {
      const source = snapshot.variables[pos];
      const clone = new Variable(source.name, source.group);
      for (let inner = 0; inner < source.samples.length; inner += 1) {
        clone.samples.push([source.samples[inner][0], source.samples[inner][1]]);
      }
      this.variables.push(clone);
    }
  }
}

module.exports = { Variable, Store };
