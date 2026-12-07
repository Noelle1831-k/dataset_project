"use strict";

const MAX_RECORDS = 1000;
const MAX_TAGS = 8;

function makeRecord(rid, project, module, sev, ts, msg) {
  return {
    id: rid,
    project: project,
    module: module,
    sev: sev,
    ts: ts,
    msg: msg,
    status: "open",
    tags: [],
  };
}

function cloneRecord(rec) {
  return {
    id: rec.id,
    project: rec.project,
    module: rec.module,
    sev: rec.sev,
    ts: rec.ts,
    msg: rec.msg,
    status: rec.status,
    tags: rec.tags.slice(),
  };
}

class Store {
  constructor() {
    this.items = new Map();
  }

  has(rid) {
    return this.items.has(rid);
  }

  get(rid) {
    if (!this.items.has(rid)) {
      return null;
    }
    return this.items.get(rid);
  }

  isFull() {
    return this.items.size >= MAX_RECORDS;
  }

  put(rec) {
    this.items.set(rec.id, rec);
  }

  drop(rid) {
    if (!this.items.has(rid)) {
      return null;
    }
    const rec = this.items.get(rid);
    this.items.delete(rid);
    return rec;
  }

  ids() {
    const keys = Array.from(this.items.keys());
    keys.sort(function (a, b) {
      return a - b;
    });
    return keys;
  }

  count() {
    return this.items.size;
  }

  projects() {
    const seen = [];
    const ids = this.ids();
    for (let i = 0; i < ids.length; i += 1) {
      const name = this.items.get(ids[i]).project;
      if (!seen.includes(name)) {
        seen.push(name);
      }
    }
    return seen;
  }

  filterIds(project, sev, status, tag) {
    const out = [];
    const ids = this.ids();
    for (let i = 0; i < ids.length; i += 1) {
      const rec = this.items.get(ids[i]);
      if (project !== "*" && rec.project !== project) {
        continue;
      }
      if (sev !== "*" && rec.sev !== sev) {
        continue;
      }
      if (status !== "*" && rec.status !== status) {
        continue;
      }
      if (tag !== "*" && !rec.tags.includes(tag)) {
        continue;
      }
      out.push(ids[i]);
    }
    return out;
  }
}

module.exports = { MAX_RECORDS, MAX_TAGS, makeRecord, cloneRecord, Store };
