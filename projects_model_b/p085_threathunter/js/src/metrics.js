"use strict";

const { STATUSES, riskScore } = require("./domain");

function median(sortedValues) {
  const count = sortedValues.length;
  if (count === 0) return 0;
  const middle = Math.floor(count / 2);
  if (count % 2 === 1) return sortedValues[middle];
  return Math.floor((sortedValues[middle - 1] + sortedValues[middle]) / 2);
}

function evaluateMetrics(records) {
  const count = records.length;
  const confidences = records.map((record) => record.confidence).sort((a, b) => a - b);
  let totalConfidence = 0;
  for (const value of confidences) totalConfidence += value;
  let totalRisk = 0;
  let maxRisk = 0;
  for (const record of records) {
    const score = riskScore(record);
    totalRisk += score;
    if (score > maxRisk) maxRisk = score;
  }
  const counts = { OPEN: 0, INVESTIGATING: 0, MITIGATED: 0, CLOSED: 0 };
  for (const record of records) counts[record.status] += 1;
  const p90Index = count === 0 ? 0 : Math.floor((90 * (count - 1)) / 100);
  return {
    total: count,
    status: counts,
    avgConfidence: count === 0 ? 0 : Math.floor(totalConfidence / count),
    medianConfidence: median(confidences),
    p90Confidence: count === 0 ? 0 : confidences[p90Index],
    totalRisk,
    maxRisk,
  };
}

function formatSummary(stats) {
  const counts = stats.status;
  return `REPORT total=${stats.total} open=${counts.OPEN} ` +
    `investigating=${counts.INVESTIGATING} mitigated=${counts.MITIGATED} ` +
    `closed=${counts.CLOSED} avg_confidence=${stats.avgConfidence} ` +
    `median_confidence=${stats.medianConfidence} p90_confidence=${stats.p90Confidence} ` +
    `total_risk=${stats.totalRisk} max_risk=${stats.maxRisk}`;
}

function formatThreat(record) {
  return `THREAT id=${record.id} severity=${record.severity} ` +
    `confidence=${record.confidence} status=${record.status} source=${record.source} ` +
    `host=${record.host} risk=${riskScore(record)}`;
}

module.exports = { evaluateMetrics, formatSummary, formatThreat, median };
