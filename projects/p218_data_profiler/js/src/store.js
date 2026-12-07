"use strict";

const MAX_RECORDS = 4096;

class Record {
  constructor(id, name, score, city) {
    this.id = id;
    this.name = name;
    this.score = score;
    this.city = city;
  }

  copy() {
    return new Record(this.id, this.name, this.score, this.city);
  }

  missing(field) {
    if (field === "name") {
      return this.name === "_";
    }
    if (field === "city") {
      return this.city === "_";
    }
    return this.score < 0;
  }
}

class Store {
  constructor() {
    this.rows = new Map();
  }

  count() {
    return this.rows.size;
  }

  get(id) {
    return this.rows.get(id);
  }

  insert(record) {
    if (this.rows.size >= MAX_RECORDS) {
      return false;
    }
    this.rows.set(record.id, record);
    return true;
  }

  remove(id) {
    const record = this.rows.get(id);
    this.rows.delete(id);
    return record === undefined ? null : record;
  }

  all() {
    const keys = Array.from(this.rows.keys());
    keys.sort((a, b) => a - b);
    return keys.map((key) => this.rows.get(key));
  }
}

module.exports = { MAX_RECORDS, Record, Store };
