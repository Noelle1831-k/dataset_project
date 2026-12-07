"use strict";

class Store {
  constructor() {
    this.records = [];
    this.nextId = 1;
  }

  findId(recordId) {
    for (let index = 0; index < this.records.length; index += 1) {
      if (this.records[index].id === recordId) {
        return this.records[index];
      }
    }
    return null;
  }

  findPair(sym, day) {
    for (let index = 0; index < this.records.length; index += 1) {
      const rec = this.records[index];
      if (rec.sym === sym && rec.day === day) {
        return rec;
      }
    }
    return null;
  }

  add(sym, day, severity, duration) {
    const rec = { id: this.nextId, sym, day, severity, duration };
    this.nextId += 1;
    this.records.push(rec);
    return Object.assign({}, rec);
  }

  removeId(recordId) {
    for (let index = 0; index < this.records.length; index += 1) {
      if (this.records[index].id === recordId) {
        this.records.splice(index, 1);
        return true;
      }
    }
    return false;
  }

  replace(rec) {
    for (let index = 0; index < this.records.length; index += 1) {
      if (this.records[index].id === rec.id) {
        this.records[index] = Object.assign({}, rec);
        return true;
      }
    }
    return false;
  }

  restore(rec) {
    if (this.findPair(rec.sym, rec.day) !== null) {
      return false;
    }
    this.records.push(Object.assign({}, rec));
    if (rec.id >= this.nextId) {
      this.nextId = rec.id + 1;
    }
    return true;
  }

  sortedRecords() {
    const copy = this.records.map((rec) => Object.assign({}, rec));
    copy.sort((left, right) => {
      if (left.day !== right.day) {
        return left.day - right.day;
      }
      return left.id - right.id;
    });
    return copy;
  }

  matching(sym) {
    if (sym === "*") {
      return this.records.map((rec) => Object.assign({}, rec));
    }
    const rows = [];
    for (let index = 0; index < this.records.length; index += 1) {
      if (this.records[index].sym === sym) {
        rows.push(Object.assign({}, this.records[index]));
      }
    }
    return rows;
  }
}

module.exports = { Store };
