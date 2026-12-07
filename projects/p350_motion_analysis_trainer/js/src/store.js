"use strict";

const { MAX_RECORDS } = require("./parser");

class Record {
  constructor(rid, athlete, sport, score, frames) {
    this.id = rid;
    this.athlete = athlete;
    this.sport = sport;
    this.score = score;
    this.frames = frames;
  }

  fields() {
    return [this.id, this.athlete, this.sport, this.score, this.frames];
  }

  clone() {
    return new Record(this.id, this.athlete, this.sport, this.score, this.frames);
  }
}

class Store {
  constructor() {
    this.records = new Map();
    this.capacity = MAX_RECORDS;
  }

  reset() {
    this.records = new Map();
  }

  size() {
    return this.records.size;
  }

  get(rid) {
    const rec = this.records.get(rid);
    if (rec === undefined) {
      return null;
    }
    return rec;
  }

  contains(rid) {
    return this.records.has(rid);
  }

  insert(rec) {
    if (this.records.size >= this.capacity) {
      return false;
    }
    this.records.set(rec.id, rec);
    return true;
  }

  remove(rid) {
    const rec = this.get(rid);
    if (rec === null) {
      return null;
    }
    this.records.delete(rid);
    return rec;
  }

  allRecords() {
    const keys = Array.from(this.records.keys());
    keys.sort((left, right) => left - right);
    const out = [];
    for (const key of keys) {
      out.push(this.records.get(key));
    }
    return out;
  }

  bySport(sport) {
    const out = [];
    for (const rec of this.allRecords()) {
      if (rec.sport === sport) {
        out.push(rec);
      }
    }
    return out;
  }
}

module.exports = { Record, Store };
