"use strict";

const { STATUS_DETECTED } = require("./parser");

class Threat {
  constructor(ident, name, severity, size, status) {
    this.ident = ident;
    this.name = name;
    this.severity = severity;
    this.size = size;
    this.status = status;
  }

  copy() {
    return new Threat(this.ident, this.name, this.severity, this.size, this.status);
  }
}

class Store {
  constructor() {
    this.records = new Map();
  }

  contains(ident) {
    return this.records.has(ident);
  }

  add(ident, name, severity, size) {
    const threat = new Threat(ident, name, severity, size, STATUS_DETECTED);
    this.records.set(ident, threat);
    return threat;
  }

  get(ident) {
    if (!this.records.has(ident)) {
      return undefined;
    }
    return this.records.get(ident);
  }

  drop(ident) {
    if (this.records.has(ident)) {
      this.records.delete(ident);
    }
  }

  restore(threat) {
    this.records.set(threat.ident, threat.copy());
  }

  values() {
    return Array.from(this.records.values());
  }

  total() {
    return this.records.size;
  }
}

module.exports = { Threat, Store };
