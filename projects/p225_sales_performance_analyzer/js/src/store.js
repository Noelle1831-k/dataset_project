"use strict";

const { fail, ID_MIN, ID_MAX } = require("./parser");

const MAX_RECORDS = 512;
const MAX_HISTORY = 4096;

function makeRecord(rid, rep, region, amount, units) {
  return { id: rid, rep: rep, region: region, amount: amount, units: units };
}

class Store {
  constructor() {
    this.records = new Map();
    this.peakSize = 0;
  }

  size() {
    return this.records.size;
  }

  has(rid) {
    return this.records.has(rid);
  }

  get(rid) {
    const rec = this.records.get(rid);
    return rec === undefined ? null : rec;
  }

  require(rid) {
    const rec = this.records.get(rid);
    if (rec === undefined) {
      fail("NOENT");
    }
    return rec;
  }

  insert(rec) {
    const rid = rec.id;
    if (rid < ID_MIN || rid > ID_MAX) {
      fail("RANGE");
    }
    if (this.records.has(rid)) {
      fail("DUP");
    }
    if (this.records.size >= MAX_RECORDS) {
      fail("LIMIT");
    }
    this.records.set(rid, rec);
    if (this.records.size > this.peakSize) {
      this.peakSize = this.records.size;
    }
    return true;
  }

  remove(rid) {
    if (!this.records.has(rid)) {
      fail("NOENT");
    }
    const rec = this.records.get(rid);
    this.records.delete(rid);
    return rec;
  }

  replace(rid, amount, units) {
    const rec = this.records.get(rid);
    if (rec === undefined) {
      fail("NOENT");
    }
    rec.amount = amount;
    rec.units = units;
    return rec;
  }

  idsSorted() {
    const ids = Array.from(this.records.keys());
    ids.sort((left, right) => left - right);
    return ids;
  }

  cloneRecord(rec) {
    return makeRecord(rec.id, rec.rep, rec.region, rec.amount, rec.units);
  }
}

module.exports = { MAX_RECORDS, MAX_HISTORY, makeRecord, Store };
