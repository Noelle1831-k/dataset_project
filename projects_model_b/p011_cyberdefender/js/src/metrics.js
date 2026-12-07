"use strict";

const { riskOf } = require("./domain");

function computeReport(records) {
  const total = records.length;
  if (total === 0) {
    return {
      total: 0, open: 0, mitigated: 0, ignored: 0,
      critical: 0, mean: 0, median: 0, max: 0
    };
  }
  const risks = [];
  let openCount = 0;
  let mitigated = 0;
  let ignored = 0;
  let critical = 0;
  let totalRisk = 0;
  for (const item of records) {
    const risk = riskOf(item);
    risks.push(risk);
    totalRisk += risk;
    if (item.status === "OPEN") {
      openCount += 1;
    } else if (item.status === "MITIGATED") {
      mitigated += 1;
    } else {
      ignored += 1;
    }
    if (item.status === "OPEN" && item.severity >= 4 && item.confidence >= 8500) {
      critical += 1;
    }
  }
  risks.sort((left, right) => left - right);
  const middle = Math.floor(total / 2);
  const median = total % 2 === 1
    ? risks[middle]
    : Math.floor((risks[middle - 1] + risks[middle]) / 2);
  return {
    total: total,
    open: openCount,
    mitigated: mitigated,
    ignored: ignored,
    critical: critical,
    mean: Math.floor(totalRisk / total),
    median: median,
    max: risks[risks.length - 1]
  };
}

function formatRecord(threat) {
  return "id=" + threat.id + " severity=" + threat.severity +
    " confidence=" + threat.confidence + " status=" + threat.status +
    " source=" + threat.source + " risk=" + riskOf(threat) +
    " revision=" + threat.revision;
}

function formatRank(rank, threat) {
  return "RANK " + rank + " id=" + threat.id + " risk=" + riskOf(threat) +
    " severity=" + threat.severity + " confidence=" + threat.confidence;
}

function formatReport(stats) {
  return "OK REPORT total=" + stats.total + " open=" + stats.open +
    " mitigated=" + stats.mitigated + " ignored=" + stats.ignored +
    " critical=" + stats.critical + " mean_risk=" + stats.mean +
    " median_risk=" + stats.median + " max_risk=" + stats.max;
}

module.exports = { computeReport, formatRecord, formatRank, formatReport };
