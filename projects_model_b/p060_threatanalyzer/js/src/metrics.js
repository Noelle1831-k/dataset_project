"use strict";
const { ALERT_RISK, risk } = require("./domain");

const statusNames = ["open", "triage", "closed"];

function renderThreat(threat) {
  return `THREAT id=${threat.id} severity=${threat.severity} confidence=${threat.confidence} ` +
    `risk=${risk(threat)} status=${threat.status} source=${threat.source} category=${threat.category}`;
}

function renderReport(registry, journal) {
  const rows = registry.all();
  const risks = rows.map(risk).sort((left, right) => left - right);
  const total = risks.length;
  let mean = 0;
  let median = 0;
  let p90 = 0;
  let maximum = 0;
  if (total > 0) {
    const sum = risks.reduce((acc, value) => acc + value, 0);
    mean = Math.floor(sum / total);
    median = risks[Math.floor((total - 1) / 2)];
    p90 = risks[Math.floor((9 * total - 1) / 10)];
    maximum = risks[total - 1];
  }
  const counts = { open: 0, triage: 0, closed: 0 };
  for (const threat of rows) counts[threat.status] += 1;
  const alerts = risks.filter((value) => value >= ALERT_RISK).length;
  return `REPORT total=${total} open=${counts.open} triage=${counts.triage} ` +
    `closed=${counts.closed} alerts=${alerts} mean_risk=${mean} median_risk=${median} ` +
    `p90_risk=${p90} max_risk=${maximum} journal=${journal.count()}`;
}

function renderRank(position, threat, score) {
  return `RANK pos=${position} id=${threat.id} score=${score}`;
}

module.exports = { renderThreat, renderReport, renderRank, statusNames };
