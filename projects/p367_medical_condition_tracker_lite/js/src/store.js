"use strict";

class Condition {
  constructor(cid, name, severity, duration, symptom) {
    this.id = cid;
    this.name = name;
    this.severity = severity;
    this.duration = duration;
    this.symptom = symptom;
    this.status = "ACTIVE";
    this.logs = [];
  }

  clone() {
    const other = new Condition(this.id, this.name, this.severity, this.duration, this.symptom);
    other.status = this.status;
    for (let i = 0; i < this.logs.length; i += 1) {
      const entry = this.logs[i];
      other.logs.push([entry[0], entry[1], entry[2]]);
    }
    return other;
  }

  logCount() {
    return this.logs.length;
  }
}

class Store {
  constructor() {
    this.items = new Map();
    this.order = [];
    this.nextId = 1;
    this.byName = new Map();
  }

  reset() {
    this.items = new Map();
    this.order = [];
    this.nextId = 1;
    this.byName = new Map();
  }

  nameTaken(name) {
    return this.byName.has(name);
  }

  get(cid) {
    if (!this.items.has(cid)) {
      return undefined;
    }
    return this.items.get(cid);
  }

  insert(cond) {
    this.items.set(cond.id, cond);
    this.order.push(cond.id);
    this.byName.set(cond.name, cond.id);
    if (cond.id >= this.nextId) {
      this.nextId = cond.id + 1;
    }
    return cond;
  }

  remove(cid) {
    const cond = this.get(cid);
    if (cond === undefined) {
      return undefined;
    }
    this.items.delete(cid);
    this.byName.delete(cond.name);
    const kept = [];
    for (let i = 0; i < this.order.length; i += 1) {
      if (this.order[i] !== cid) {
        kept.push(this.order[i]);
      }
    }
    this.order = kept;
    return cond;
  }

  allIds() {
    const out = [];
    for (let i = 0; i < this.order.length; i += 1) {
      const cid = this.order[i];
      if (this.items.has(cid)) {
        out.push(cid);
      }
    }
    return out;
  }

  selected(mode) {
    const rows = [];
    const ids = this.allIds();
    for (let i = 0; i < ids.length; i += 1) {
      const cond = this.items.get(ids[i]);
      if (mode === "ALL" || cond.status === mode) {
        rows.push(cond);
      }
    }
    return rows;
  }

  snapshot() {
    const items = new Map();
    for (let i = 0; i < this.order.length; i += 1) {
      const cid = this.order[i];
      if (this.items.has(cid)) {
        items.set(cid, this.items.get(cid).clone());
      }
    }
    return { nextId: this.nextId, order: this.order.slice(), items };
  }

  restore(data) {
    this.reset();
    this.nextId = data.nextId;
    for (let i = 0; i < data.order.length; i += 1) {
      const cid = data.order[i];
      if (data.items.has(cid)) {
        this.insert(data.items.get(cid).clone());
      }
    }
    this.nextId = data.nextId;
  }
}

module.exports = { Condition, Store };
