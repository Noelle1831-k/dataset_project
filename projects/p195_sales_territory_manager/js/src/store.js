// Core entity containers, insertion-ordered lookup and state snapshots.

const MAX_SALES = 100000000;

class Rep {
  constructor(rid, name) {
    this.rid = rid;
    this.name = name;
    this.active = true;
  }
}

class Terr {
  constructor(tid, name, quota, region) {
    this.tid = tid;
    this.name = name;
    this.quota = quota;
    this.region = region;
    this.sales = 0;
    this.rep = null;
  }
}

class Store {
  constructor() {
    this.reps = new Map();
    this.terrs = new Map();
  }

  rep(rid) {
    return this.reps.get(rid) || null;
  }

  terr(tid) {
    return this.terrs.get(tid) || null;
  }

  addRep(rid, name) {
    const item = new Rep(rid, name);
    this.reps.set(rid, item);
    return item;
  }

  addTerr(tid, name, quota, region) {
    const item = new Terr(tid, name, quota, region);
    this.terrs.set(tid, item);
    return item;
  }

  repCount() {
    return this.reps.size;
  }

  terrCount() {
    return this.terrs.size;
  }

  assignedTerrs(rid) {
    const out = [];
    for (const item of this.terrs.values()) {
      if (item.rep === rid) {
        out.push(item);
      }
    }
    return out;
  }

  dropRep(rid) {
    if (!this.reps.has(rid)) {
      return false;
    }
    for (const item of this.terrs.values()) {
      if (item.rep === rid) {
        item.rep = null;
      }
    }
    this.reps.delete(rid);
    return true;
  }

  snapshot() {
    const reps = [];
    for (const item of this.reps.values()) {
      reps.push({ rid: item.rid, name: item.name, active: item.active });
    }
    const terrs = [];
    for (const item of this.terrs.values()) {
      terrs.push({
        tid: item.tid,
        name: item.name,
        quota: item.quota,
        region: item.region,
        sales: item.sales,
        rep: item.rep,
      });
    }
    return { reps, terrs };
  }

  restore(snap) {
    this.reps = new Map();
    for (const row of snap.reps) {
      const item = new Rep(row.rid, row.name);
      item.active = row.active;
      this.reps.set(row.rid, item);
    }
    this.terrs = new Map();
    for (const row of snap.terrs) {
      const item = new Terr(row.tid, row.name, row.quota, row.region);
      item.sales = row.sales;
      item.rep = row.rep;
      this.terrs.set(row.tid, item);
    }
  }
}

module.exports = { MAX_SALES, Rep, Terr, Store };
