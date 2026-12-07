'use strict';
// Integer statistical rollups and canonical output formatters.
function nearestRank(sortedValues, pct) {
  const size = sortedValues.length;
  if (size === 0) {
    return 0;
  }
  let index = Math.floor((pct * size + 99) / 100) - 1;
  if (index < 0) {
    index = 0;
  }
  if (index >= size) {
    index = size - 1;
  }
  return sortedValues[index];
}

function analyze(items) {
  const size = items.length;
  if (size === 0) {
    return { n: 0, enrolled: 0, meanFee: 0, medianFee: 0,
      p95Fee: 0, outliers: 0, scoreTotal: 0, hot: 0 };
  }
  const fees = items.map((item) => item.fee).sort((a, b) => a - b);
  let totalFee = 0;
  let enrolled = 0;
  let scoreTotal = 0;
  let hot = 0;
  items.forEach((item) => {
    totalFee += item.fee;
    enrolled += item.enrolled;
    scoreTotal += item.score();
    if (item.status() === "HOT") {
      hot += 1;
    }
  });
  const meanFee = Math.floor(totalFee / size);
  const limit = 2 * meanFee;
  let outliers = 0;
  fees.forEach((value) => {
    if (value > limit) {
      outliers += 1;
    }
  });
  return { n: size, enrolled: enrolled, meanFee: meanFee,
    medianFee: fees[Math.floor((size - 1) / 2)], p95Fee: nearestRank(fees, 95),
    outliers: outliers, scoreTotal: scoreTotal, hot: hot };
}

function formatClass(item) {
  return "CLASS id=" + item.cid + " style=" + item.style + " level=" + item.level +
    " fee=" + item.fee + " enrolled=" + item.enrolled + " rating=" + item.rating +
    " score=" + item.score() + " status=" + item.status();
}

function formatRank(pos, item) {
  return "RANK pos=" + pos + " id=" + item.cid + " score=" + item.score();
}

function formatReport(stats) {
  return "OK REPORT n=" + stats.n + " enrolled=" + stats.enrolled +
    " mean_fee=" + stats.meanFee + " median_fee=" + stats.medianFee +
    " p95_fee=" + stats.p95Fee + " outliers=" + stats.outliers +
    " score_total=" + stats.scoreTotal + " hot=" + stats.hot;
}

module.exports = { nearestRank, analyze, formatClass, formatRank, formatReport };
