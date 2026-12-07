const CAPACITY = 200;

class Store {
  constructor(capacity = CAPACITY) {
    this.capacity = capacity;
    this.records = new Map();
  }

  count() {
    return this.records.size;
  }

  get(rid) {
    const rec = this.records.get(rid);
    return rec === undefined ? null : rec;
  }

  has(rid) {
    return this.records.has(rid);
  }

  insert(rec) {
    if (this.records.size >= this.capacity) {
      return false;
    }
    this.records.set(rec.id, rec);
    return true;
  }

  replace(rec) {
    this.records.set(rec.id, rec);
  }

  remove(rid) {
    if (!this.records.has(rid)) {
      return false;
    }
    this.records.delete(rid);
    return true;
  }

  ids() {
    return Array.from(this.records.keys()).sort();
  }

  allRecords() {
    const keys = this.ids();
    const out = [];
    for (let i = 0; i < keys.length; i += 1) {
      out.push(this.records.get(keys[i]));
    }
    return out;
  }
}

function snapshot(rec) {
  return {
    id: rec.id,
    mode: rec.mode,
    dist: rec.dist,
    start: rec.start,
    traffic: rec.traffic,
    dur: rec.dur,
    actual: rec.actual,
  };
}

function makeRecord(rid, mode, dist, start, traffic, dur) {
  return { id: rid, mode, dist, start, traffic, dur, actual: null };
}

module.exports = { CAPACITY, Store, snapshot, makeRecord };
