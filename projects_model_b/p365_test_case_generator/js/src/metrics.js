"use strict";

function evaluateMetrics(reg) {
  const rows = reg.allRows();
  const count = rows.length;
  if (count === 0) {
    return ["REPORT count=0 cases=0 mean_cov=0 median_cov=0 p90_cov=0 outliers=0"];
  }
  const values = rows.map((row) => row.coverage).sort((left, right) => left - right);
  const totalCov = values.reduce((total, value) => total + value, 0);
  const meanCov = Math.floor(totalCov / count);
  const medianCov = values[Math.floor((count - 1) / 2)];
  const p90Cov = values[Math.floor((9 * (count - 1)) / 10)];
  const flagged = rows.filter((row) => row.coverage < meanCov - 1500 || row.coverage > meanCov + 1500);
  const sortedFlags = flagged.slice().sort((left, right) => {
    if (left.sid < right.sid) return -1;
    if (left.sid > right.sid) return 1;
    return 0;
  });
  const lines = ["REPORT count=" + count + " cases=" + reg.totalCases() + " mean_cov=" + meanCov
    + " median_cov=" + medianCov + " p90_cov=" + p90Cov + " outliers=" + flagged.length];
  for (const row of sortedFlags) lines.push("FLAG " + row.sid + " coverage=" + row.coverage);
  return lines;
}

module.exports = { evaluateMetrics };
