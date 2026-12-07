"use strict";

const { territoryScore } = require("./domain");

function evaluateReport(entities, historyDepth) {
  const count = entities.length;
  let totalQuota = 0;
  let totalRevenue = 0;
  let totalCustomers = 0;
  let totalScore = 0;
  let lowCoverage = 0;
  const scores = [];
  for (const entity of entities) {
    totalQuota += entity.quota;
    totalRevenue += entity.revenue;
    totalCustomers += entity.customers;
    const score = territoryScore(entity);
    totalScore += score;
    scores.push(score);
    if (score < 4000) lowCoverage += 1;
  }
  scores.sort((left, right) => left - right);
  const attainment = totalQuota > 0
    ? Math.min(Math.floor((totalRevenue * 10000) / totalQuota), 10000) : 0;
  const mean = count === 0 ? 0 : Math.floor(totalScore / count);
  let median = 0;
  let p90 = 0;
  if (count > 0) {
    median = count % 2 === 1
      ? scores[Math.floor(count / 2)]
      : Math.floor((scores[count / 2 - 1] + scores[count / 2]) / 2);
    p90 = scores[Math.floor(((count - 1) * 90) / 100)];
  }
  return {
    count, quota: totalQuota, revenue: totalRevenue, customers: totalCustomers,
    attainment, mean, median, p90, low: lowCoverage, history: historyDepth,
  };
}

function renderReport(report) {
  return `OK REPORT N=${report.count} QUOTA=${report.quota} `
    + `REVENUE=${report.revenue} CUSTOMERS=${report.customers} `
    + `ATTAINMENT_BPS=${report.attainment} MEAN_SCORE=${report.mean} `
    + `MEDIAN_SCORE=${report.median} P90_SCORE=${report.p90} `
    + `LOW_COVERAGE=${report.low} HISTORY=${report.history}`;
}

module.exports = { evaluateReport, renderReport };
