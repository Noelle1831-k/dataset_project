"use strict";

const CAPACITY = 1000;

function newRecord(fid, name, score, size, cls, flags) {
  return {
    fid: fid,
    name: name,
    score: score,
    size: size,
    cls: cls,
    flags: flags,
    quarantined: false
  };
}

function snapshotOf(rec) {
  return [rec.fid, rec.name, rec.score, rec.size, rec.cls, rec.flags, rec.quarantined];
}

function compareIds(left, right) {
  if (left < right) {
    return -1;
  }
  if (left > right) {
    return 1;
  }
  return 0;
}

class Store {
  constructor() {
    this.records = new Map();
  }

  count() {
    return this.records.size;
  }

  get(fid) {
    const rec = this.records.get(fid);
    return rec === undefined ? null : rec;
  }

  has(fid) {
    return this.records.has(fid);
  }

  insert(rec) {
    this.records.set(rec.fid, rec);
    return rec;
  }

  erase(fid) {
    const rec = this.records.get(fid);
    if (rec === undefined) {
      return null;
    }
    this.records.delete(fid);
    return rec;
  }

  all() {
    return Array.from(this.records.values());
  }

  sortedIds() {
    return Array.from(this.records.keys()).sort(compareIds);
  }

  atCapacity() {
    return this.records.size >= CAPACITY;
  }

  rebuild(snap) {
    const rec = newRecord(snap[0], snap[1], snap[2], snap[3], snap[4], snap[5]);
    rec.quarantined = snap[6];
    return this.insert(rec);
  }

  scores() {
    return this.all().map(function (rec) {
      return rec.score;
    });
  }
}

module.exports = {
  CAPACITY,
  newRecord,
  snapshotOf,
  compareIds,
  Store
};
