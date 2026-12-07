"use strict";

const domain = require("./domain");

const RISK_KEYS = ["LOW", "MEDIUM", "HIGH", "CRITICAL"];

function meanValue(values) {
  const total = values.reduce((accumulator, item) => accumulator + item, 0);
  return Math.floor(total / values.length);
}

function medianValue(values) {
  const ordered = values.slice().sort((left, right) => left - right);
  return ordered[Math.floor((ordered.length - 1) / 2)];
}

function percentile90(values) {
  const ordered = values.slice().sort((left, right) => left - right);
  const rank = Math.floor((9 * ordered.length + 9) / 10);
  return ordered[rank - 1];
}

function riskCounts(records) {
  const counts = {};
  for (const key of RISK_KEYS) {
    counts[key] = 0;
  }
  for (const record of records) {
    counts[domain.classifyRisk(record)] += 1;
  }
  return counts;
}

function formatRank(position, record) {
  return `OK RANK rank=${position} id=${record.ident} score=${domain.computeScore(record)} risk=${domain.classifyRisk(record)}`;
}

function formatInspection(record) {
  return `OK INSPECT id=${record.ident} score=${domain.computeScore(record)} risk=${domain.classifyRisk(record)} ` +
    `cyclomatic=${record.cyclomatic} nesting=${record.nesting} duplication=${record.duplication} ` +
    `loc=${record.loc} revisions=${record.revisions} suggestions=${domain.listSuggestions(record).join("|")}`;
}

function formatReport(records) {
  const scores = records.map((item) => domain.computeScore(item));
  const counts = riskCounts(records);
  return `OK REPORT count=${records.length} mean=${meanValue(scores)} median=${medianValue(scores)} ` +
    `p90=${percentile90(scores)} min=${Math.min(...scores)} max=${Math.max(...scores)} ` +
    `low=${counts.LOW} medium=${counts.MEDIUM} high=${counts.HIGH} critical=${counts.CRITICAL}`;
}

module.exports = { meanValue, medianValue, percentile90, riskCounts, formatRank, formatInspection, formatReport };
