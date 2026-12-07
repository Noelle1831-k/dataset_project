"use strict";

const { OUTLIER_BAND } = require("./domain");

function percentile(values, num) {
  const count = values.length;
  if (count === 0) {
    return 0;
  }
  let index = Math.floor((num * count + 9) / 10) - 1;
  if (index < 0) {
    index = 0;
  }
  if (index >= count) {
    index = count - 1;
  }
  return values[index];
}

function median(values) {
  const count = values.length;
  if (count === 0) {
    return 0;
  }
  const middle = Math.floor(count / 2);
  if (count % 2 === 1) {
    return values[middle];
  }
  return Math.floor((values[middle - 1] + values[middle]) / 2);
}

function meanBps(total, count) {
  if (count <= 0) {
    return 0;
  }
  return Math.floor(total * 10000 / count);
}

function evaluateRollup(values) {
  const ordered = values.slice().sort((left, right) => left - right);
  let total = 0;
  for (const value of ordered) {
    total += value;
  }
  const count = ordered.length;
  const meanUnits = count > 0 ? Math.floor(total / count) : 0;
  let outliers = 0;
  for (const value of ordered) {
    const distance = value >= meanUnits ? value - meanUnits : meanUnits - value;
    if (distance > OUTLIER_BAND) {
      outliers += 1;
    }
  }
  const spread = count > 0 ? ordered[count - 1] - ordered[0] : 0;
  return {
    count,
    sum: total,
    meanBps: meanBps(total, count),
    median: median(ordered),
    p90: percentile(ordered, 9),
    spread,
    outliers,
  };
}

function renderFind(nbId, total, matched, rows) {
  const lines = ["FIND nb=" + nbId + " total=" + total + " matched=" + matched +
    " shown=" + rows.length];
  for (let index = 0; index < rows.length; index += 1) {
    const idea = rows[index];
    lines.push("IDX " + (index + 1) + " id=" + idea.ideaId + " weight=" + idea.weight +
      " label=" + idea.label + " color=" + idea.color + " tool=" + idea.tool +
      " page=" + idea.pageId);
  }
  return lines;
}

function renderBoard(nbId, pages, summary, limit) {
  const lines = ["BOARD nb=" + nbId + " pages=" + pages.length + " ideas=" +
    summary.count + " sum=" + summary.sum + " mean_bps=" + summary.meanBps +
    " median=" + summary.median + " p90=" + summary.p90 + " spread=" +
    summary.spread + " outliers=" + summary.outliers];
  const shown = pages.slice(0, limit);
  for (let index = 0; index < shown.length; index += 1) {
    const row = shown[index];
    lines.push("PAGE " + (index + 1) + " id=" + row.pageId + " score=" + row.score +
      " ideas=" + row.count + " mean_bps=" + meanBps(row.score, row.count) +
      " order=" + row.order);
  }
  return lines;
}

module.exports = {
  percentile, median, meanBps, evaluateRollup, renderFind, renderBoard,
};
