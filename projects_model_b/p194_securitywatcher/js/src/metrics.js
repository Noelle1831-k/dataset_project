"use strict";

const { HIGH_RISK } = require("./domain");

function evaluateMetrics(entities) {
  let active = 0;
  let quarantined = 0;
  let removed = 0;
  let alerts = 0;
  let riskSum = 0;
  const risks = [];
  for (const entity of entities) {
    riskSum += entity.risk;
    risks.push(entity.risk);
    if (entity.status === "active") {
      active += 1;
      if (entity.risk >= HIGH_RISK) {
        alerts += 1;
      }
    } else if (entity.status === "quarantined") {
      quarantined += 1;
    } else {
      removed += 1;
    }
  }
  risks.sort((a, b) => a - b);
  const total = entities.length;
  let average = 0;
  let median = 0;
  let p90 = 0;
  if (total > 0) {
    average = Math.floor((riskSum * 100) / total);
    const middle = Math.floor(total / 2);
    if (total % 2 === 1) {
      median = risks[middle] * 100;
    } else {
      median = (risks[middle - 1] + risks[middle]) * 50;
    }
    const rank = Math.floor((9 * total + 9) / 10);
    p90 = risks[rank - 1];
  }
  let health = 10000 - average - 250 * alerts;
  if (health < 0) {
    health = 0;
  }
  return { total, active, quarantined, removed, alerts, average, median, p90, health };
}

function formatReport(summary) {
  return `REPORT total=${summary.total} active=${summary.active} `
    + `quarantined=${summary.quarantined} removed=${summary.removed} `
    + `alerts=${summary.alerts} avg_bp=${summary.average} `
    + `median_bp=${summary.median} p90=${summary.p90} health=${summary.health}`;
}

module.exports = { evaluateMetrics, formatReport };
