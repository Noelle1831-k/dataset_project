"use strict";

function evaluateMetrics(items) {
  const risks = items.map((item) => item.risk).sort((a, b) => a - b);
  const total = items.length;
  if (total === 0) {
    return {
      total: 0, active: 0, quarantined: 0, avg: 0, median: 0,
      p90: 0, min: 0, max: 0, threats: 0, high: 0, zones: 0,
    };
  }
  let active = 0;
  let threats = 0;
  let high = 0;
  const zones = new Set();
  for (const item of items) {
    if (!item.quarantined) active += 1;
    threats += item.threats;
    if (item.risk >= 8000) high += 1;
    zones.add(item.zone);
  }
  let median = risks[Math.floor(total / 2)];
  if (total % 2 === 0) {
    median = Math.floor((risks[total / 2 - 1] + median) / 2);
  }
  const sum = risks.reduce((acc, value) => acc + value, 0);
  return {
    total,
    active,
    quarantined: total - active,
    avg: Math.floor(sum / total),
    median,
    p90: risks[Math.floor((9 * (total - 1)) / 10)],
    min: risks[0],
    max: risks[total - 1],
    threats,
    high,
    zones: zones.size,
  };
}

function renderRow(item) {
  return `ROW ${item.id} ${item.zone} ${item.risk} ` +
    `${item.threats} ${item.quarantined ? "QUARANTINED" : "ACTIVE"}`;
}

function renderRank(position, item) {
  return `RANK ${position} ${item.id} ${item.risk} ${item.threats}`;
}

function renderReport(data) {
  return [
    `REPORT total=${data.total} active=${data.active} ` +
      `quarantined=${data.quarantined}`,
    `RISK avg=${data.avg} median=${data.median} p90=${data.p90} ` +
      `min=${data.min} max=${data.max}`,
    `THREATS total=${data.threats} high=${data.high} zones=${data.zones}`,
  ];
}

module.exports = { evaluateMetrics, renderRow, renderRank, renderReport };
