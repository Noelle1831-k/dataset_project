"use strict";

class Entry {
  constructor(eid, kind, category, amount, note) {
    this.eid = eid;
    this.kind = kind;
    this.category = category;
    this.amount = amount;
    this.note = note;
  }

  clone() {
    return new Entry(this.eid, this.kind, this.category, this.amount, this.note);
  }

  asLine() {
    const note = this.note || "-";
    return "E " + this.eid + " " + this.kind + " " + this.category + " " + this.amount + " " + note;
  }
}

class Store {
  constructor() {
    this.entries = [];
    this.limit = 0;
    this.nextId = 1;
  }

  reset() {
    this.entries = [];
    this.limit = 0;
    this.nextId = 1;
  }

  snapshot() {
    const rows = [];
    for (let i = 0; i < this.entries.length; i += 1) {
      rows.push(this.entries[i].clone());
    }
    return { entries: rows, limit: this.limit, nextId: this.nextId };
  }

  restore(snap) {
    const rows = [];
    let i = 0;
    while (i < snap.entries.length) {
      rows.push(snap.entries[i].clone());
      i += 1;
    }
    this.entries = rows;
    this.limit = snap.limit;
    this.nextId = snap.nextId;
  }

  find(eid) {
    let index = 0;
    while (index < this.entries.length) {
      if (this.entries[index].eid === eid) {
        return this.entries[index];
      }
      index += 1;
    }
    return undefined;
  }

  findIndex(eid) {
    for (let i = 0; i < this.entries.length; i += 1) {
      if (this.entries[i].eid === eid) {
        return i;
      }
    }
    return -1;
  }

  insert(kind, category, amount, note) {
    const entry = new Entry(this.nextId, kind, category, amount, note);
    this.entries.push(entry);
    this.nextId += 1;
    return entry;
  }

  removeAt(index) {
    if (index < 0 || index >= this.entries.length) {
      return undefined;
    }
    return this.entries.splice(index, 1)[0];
  }

  count() {
    return this.entries.length;
  }
}

module.exports = { Entry, Store };
