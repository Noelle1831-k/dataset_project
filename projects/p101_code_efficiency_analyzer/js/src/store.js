"use strict";

const MAX_RECORDS = 4096;

class Record {
  constructor(rid, name, n, ops, space) {
    this.rid = rid;
    this.name = name;
    this.n = n;
    this.ops = ops;
    this.space = space;
  }

  snapshot() {
    return [this.rid, this.name, this.n, this.ops, this.space];
  }

  copy() {
    return new Record(this.rid, this.name, this.n, this.ops, this.space);
  }

  get(field) {
    if (field === "n") {
      return this.n;
    }
    if (field === "ops") {
      return this.ops;
    }
    return this.space;
  }

  set(field, value) {
    if (field === "n") {
      this.n = value;
    } else if (field === "ops") {
      this.ops = value;
    } else {
      this.space = value;
    }
  }
}

class Store {
  constructor() {
    this.items = [];
  }

  count() {
    return this.items.length;
  }

  findIndex(rid) {
    let index = 0;
    while (index < this.items.length) {
      if (this.items[index].rid === rid) {
        return index;
      }
      index += 1;
    }
    return -1;
  }

  find(rid) {
    const index = this.findIndex(rid);
    if (index < 0) {
      return null;
    }
    return this.items[index];
  }

  insert(record) {
    if (this.items.length >= MAX_RECORDS) {
      return false;
    }
    if (this.findIndex(record.rid) >= 0) {
      return false;
    }
    this.items.push(record);
    return true;
  }

  removeAt(index) {
    const record = this.items[index];
    this.items.splice(index, 1);
    return record;
  }

  restore(record) {
    if (this.findIndex(record.rid) >= 0) {
      return false;
    }
    this.items.push(record);
    return true;
  }

  ordered() {
    return this.items.slice().sort((left, right) => {
      if (left.rid < right.rid) {
        return -1;
      }
      if (left.rid > right.rid) {
        return 1;
      }
      return 0;
    });
  }
}

module.exports = { MAX_RECORDS, Record, Store };
