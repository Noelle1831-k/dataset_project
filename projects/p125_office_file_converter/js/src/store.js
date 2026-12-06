"use strict";

const parser = require("./parser");

function makeJob(jid, src, dst, nbytes, pages) {
  return {
    id: jid,
    src: src,
    dst: dst,
    bytes: nbytes,
    pages: pages,
    priority: parser.DEFAULT_PRIORITY,
    status: "PENDING",
    cost: 0,
    quality: 0
  };
}

function byId(a, b) {
  if (a < b) {
    return -1;
  }
  if (a > b) {
    return 1;
  }
  return 0;
}

class Store {
  constructor() {
    this.jobs = new Map();
  }

  size() {
    return this.jobs.size;
  }

  has(jid) {
    return this.jobs.has(jid);
  }

  get(jid) {
    return this.jobs.get(jid);
  }

  mustGet(jid) {
    const job = this.jobs.get(jid);
    if (job === undefined) {
      throw new parser.Err("MISSING");
    }
    return job;
  }

  put(job) {
    this.jobs.set(job.id, job);
    return job;
  }

  drop(jid) {
    return this.jobs.delete(jid);
  }

  ids() {
    const keys = Array.from(this.jobs.keys());
    keys.sort(byId);
    return keys;
  }

  snapshot(jid) {
    const job = this.jobs.get(jid);
    if (job === undefined) {
      return null;
    }
    return Object.assign({}, job);
  }

  restore(jid, snap) {
    if (snap === null) {
      this.jobs.delete(jid);
    } else {
      this.jobs.set(jid, Object.assign({}, snap));
    }
    return snap;
  }

  pending() {
    const picked = [];
    for (const job of this.jobs.values()) {
      if (job.status === "PENDING") {
        picked.push(job);
      }
    }
    return picked;
  }

  done() {
    const picked = [];
    for (const job of this.jobs.values()) {
      if (job.status === "DONE") {
        picked.push(job);
      }
    }
    return picked;
  }

  totalBytes() {
    let total = 0;
    for (const job of this.jobs.values()) {
      total += job.bytes;
    }
    return total;
  }
}

module.exports = { makeJob, Store, byId };
