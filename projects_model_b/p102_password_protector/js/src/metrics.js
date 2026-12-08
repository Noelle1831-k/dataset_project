"use strict";

const { EXPIRED, FAIR, STRONG, WEAK, policyOk } = require("./domain");

function formatRecord(row) {
  const verdict = policyOk(row) ? "OK" : "FAIL";
  return `REC id=${row.ident} service=${row.service} score=${row.score} status=${row.status} age=${row.age} version=${row.version} policy=${verdict}`;
}

function formatRank(rank, row) {
  return `RANK rank=${rank} id=${row.ident} score=${row.score} age=${row.age} status=${row.status}`;
}

function median(values) {
  const count = values.length;
  if (count === 0) return 0;
  if (count % 2 === 1) return values[Math.floor(count / 2)];
  const left = values[count / 2 - 1];
  const right = values[count / 2];
  return Math.floor((left + right) / 2);
}

function percentileNearest(values, percent) {
  const count = values.length;
  if (count === 0) return 0;
  const rank = Math.floor((percent * count + 99) / 100);
  const index = Math.min(count - 1, Math.max(0, rank - 1));
  return values[index];
}

function evaluateMetrics(registry) {
  const rows = registry.activeRows();
  const counts = { STRONG: 0, FAIR: 0, WEAK: 0, EXPIRED: 0 };
  const scores = [];
  let risk = 0;
  for (const row of rows) {
    counts[row.status] = (counts[row.status] || 0) + 1;
    scores.push(row.score);
    if (row.status === WEAK || row.status === EXPIRED) risk += 1;
  }
  scores.sort((left, right) => left - right);
  let totalScore = 0;
  for (const value of scores) totalScore += value;
  const mean = rows.length ? Math.floor(totalScore / rows.length) : 0;
  return {
    total: rows.length,
    strong: counts[STRONG],
    fair: counts[FAIR],
    weak: counts[WEAK],
    expired: counts[EXPIRED],
    atRisk: risk,
    mean,
    median: median(scores),
    p90: percentileNearest(scores, 90),
    services: registry.serviceCount(),
  };
}

function renderReport(registry) {
  const data = evaluateMetrics(registry);
  return [
    `TOTAL ${data.total}`,
    `STRONG ${data.strong}`,
    `FAIR ${data.fair}`,
    `WEAK ${data.weak}`,
    `EXPIRED ${data.expired}`,
    `AT_RISK ${data.atRisk}`,
    `MEAN ${data.mean}`,
    `MEDIAN ${data.median}`,
    `P90 ${data.p90}`,
    `SERVICES ${data.services}`,
  ];
}

module.exports = {
  formatRecord, formatRank, median, percentileNearest, evaluateMetrics, renderReport,
};
