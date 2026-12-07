"use strict";

// Integer statistical rollups and canonical line formatters.
const { computeScore } = require("./domain");

function evaluateMetrics(jobs) {
  const count = jobs.length;
  if (count === 0) {
    return { n: 0, total: 0, mean: 0, median: 0, p95: 0, outliers: 0 };
  }
  const values = jobs.map((job) => job.size).sort((a, b) => a - b);
  let total = 0;
  for (const value of values) total += value;
  const mean = Math.floor(total / count);
  const mid = Math.floor(count / 2);
  const median = count % 2 === 1
    ? values[mid]
    : Math.floor((values[mid - 1] + values[mid]) / 2);
  const index = Math.floor(((count - 1) * 95) / 100);
  const p95 = values[index];
  let outliers = 0;
  for (const value of values) {
    if (value > median * 2) outliers += 1;
  }
  return { n: count, total, mean, median, p95, outliers };
}

function renderJob(job) {
  return "JOB id=" + job.id + " freq=" + job.freq + " dest=" + job.dest +
    " size=" + job.size + " status=" + job.status + " priority=" + job.priority;
}

function renderRank(position, job) {
  return "RANK n=" + position + " id=" + job.id + " score=" + computeScore(job);
}

function renderInspect(job) {
  return "INSPECT id=" + job.id + " src=" + job.src + " dest=" + job.dest +
    " freq=" + job.freq + " size=" + job.size + " priority=" + job.priority +
    " status=" + job.status + " runs=" + job.runs + " failures=" + job.failures +
    " bytes=" + job.bytes + " score=" + computeScore(job);
}

function renderReport(registry, journal) {
  const stats = evaluateMetrics(registry.all());
  const buckets = registry.countStatus();
  return [
    "REPORT jobs=" + stats.n,
    "STATUS READY=" + buckets.READY + " DEGRADED=" + buckets.DEGRADED +
      " SUSPENDED=" + buckets.SUSPENDED,
    "BYTES total=" + stats.total,
    "SIZE mean=" + stats.mean + " median=" + stats.median + " p95=" + stats.p95 +
      " outliers=" + stats.outliers,
    "JOURNAL depth=" + journal.depth() + " last=" + journal.lastOp(),
  ];
}

module.exports = { evaluateMetrics, renderJob, renderRank, renderInspect, renderReport };
