const domain = require("./domain");

function createRegistry() {
  const jobs = new Map();

  function add(job) {
    if (jobs.has(job.id)) {
      return false;
    }
    jobs.set(job.id, job);
    return true;
  }

  function put(job) {
    jobs.set(job.id, job);
  }

  function get(jobId) {
    return jobs.get(jobId);
  }

  function has(jobId) {
    return jobs.has(jobId);
  }

  function remove(jobId) {
    return jobs.delete(jobId);
  }

  function values() {
    return Array.from(jobs.keys()).sort().map((jobId) => jobs.get(jobId));
  }

  function count() {
    return jobs.size;
  }

  function statusCounts() {
    const counts = {};
    for (const status of domain.STATUSES) {
      counts[status] = 0;
    }
    for (const job of jobs.values()) {
      counts[job.status] += 1;
    }
    return counts;
  }

  function snapshot(jobId) {
    const job = jobs.get(jobId);
    return job === undefined ? null : domain.snapshotJob(job);
  }

  function restore(jobId, saved) {
    if (saved === null) {
      jobs.delete(jobId);
    } else {
      jobs.set(jobId, domain.jobFromSnapshot(saved));
    }
  }

  function totals() {
    let total = 0;
    let translated = 0;
    for (const job of jobs.values()) {
      total += job.total;
      translated += job.translated;
    }
    return { total, translated };
  }

  return { add, put, get, has, remove, values, count, statusCounts, snapshot, restore, totals };
}

module.exports = { createRegistry };
