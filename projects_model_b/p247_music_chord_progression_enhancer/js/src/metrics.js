"use strict";

function evaluateMetrics(rows) {
  let tensionTotal = 0;
  let beatsTotal = 0;
  let complexityTotal = 0;
  for (const row of rows) {
    tensionTotal += row.tension;
    beatsTotal += row.beats;
    complexityTotal += row.score;
  }
  const count = rows.length;
  const average = count === 0 ? 0 : Math.floor(tensionTotal / count);
  const scores = rows.map((row) => row.score).sort((left, right) => left - right);
  const median = count === 0 ? 0 : scores[Math.floor(count / 2)];
  const ranked = rows.slice().sort((left, right) => {
    if (left.score !== right.score) {
      return right.score - left.score;
    }
    if (left.cid === right.cid) {
      return 0;
    }
    return left.cid < right.cid ? -1 : 1;
  });
  return {
    count,
    beatsTotal,
    average,
    complexityTotal,
    median,
    top: ranked.slice(0, 3),
  };
}

function renderReport(summary) {
  const lines = [
    `COUNT ${summary.count}`,
    `BEATS ${summary.beatsTotal}`,
    `AVG_TENSION ${summary.average}`,
    `TOTAL_COMPLEXITY ${summary.complexityTotal}`,
    `MEDIAN_COMPLEXITY ${summary.median}`,
  ];
  if (summary.top.length === 0) {
    lines.push("TOP NONE");
  } else {
    summary.top.forEach((row, index) => {
      lines.push(`TOP ${index + 1} ${row.cid} ${row.score}`);
    });
  }
  return lines;
}

module.exports = { evaluateMetrics, renderReport };
