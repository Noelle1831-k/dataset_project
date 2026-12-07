"use strict";

// Indexed repository of backup jobs with aggregate counters.
const { cloneJob } = require("./domain");

function createRegistry() {
  const jobs = new Map();
  const order = [];
  let registers = 0;
  let removals = 0;

  function ids() {
    return Array.from(jobs.keys()).sort();
  }

  function all() {
    return ids().map((id) => jobs.get(id));
  }

  return {
    has(id) {
      return jobs.has(id);
    },
    add(job) {
      jobs.set(job.id, job);
      order.push(job.id);
      registers += 1;
    },
    get(id) {
      return jobs.get(id);
    },
    remove(id) {
      const job = jobs.get(id);
      jobs.delete(id);
      const at = order.indexOf(id);
      if (at >= 0) order.splice(at, 1);
      removals += 1;
      return job;
    },
    ids,
    all,
    size() {
      return jobs.size;
    },
    countStatus() {
      const counts = { READY: 0, DEGRADED: 0, SUSPENDED: 0 };
      for (const job of jobs.values()) counts[job.status] += 1;
      return counts;
    },
    snapshot() {
      return order.map((id) => cloneJob(jobs.get(id)));
    },
    restore(rows) {
      jobs.clear();
      order.length = 0;
      for (const row of rows) {
        jobs.set(row.id, cloneJob(row));
        order.push(row.id);
      }
    },
    counters() {
      return { registers, removals, live: jobs.size };
    },
  };
}

module.exports = { createRegistry };
