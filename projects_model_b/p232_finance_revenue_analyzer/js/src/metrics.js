"use strict";

const { attainmentBps, isOverTarget } = require("./domain");
const { topRows } = require("./search");

function summarize(sources) {
  const values = sources.map((item) => item.revenue).sort((a, b) => a - b);
  const count = values.length;
  const total = values.reduce((acc, value) => acc + value, 0);
  const target = sources.reduce((acc, item) => acc + item.target, 0);
  const mean = count > 0 ? Math.floor(total / count) : 0;
  let median = 0;
  if (count > 0) {
    median = count % 2 === 1
      ? values[Math.floor(count / 2)]
      : Math.floor((values[count / 2 - 1] + values[count / 2]) / 2);
  }
  const p90 = count > 0 ? values[Math.max(0, Math.floor((9 * count + 9) / 10) - 1)] : 0;
  const outliers = values.filter((value) => value > mean * 2).length;
  const onTarget = sources.filter((item) => isOverTarget(item)).length;
  const below = count - onTarget;
  const bps = target > 0 ? Math.floor((total * 10000) / target) : 0;
  return { count, total, target, bps, mean, median, p90, outliers, onTarget, below };
}

function renderFilter(rows) {
  const lines = rows.map((item) =>
    `SRC ${item.sourceId} ${item.category} ${item.revenue} ${item.target} ${attainmentBps(item)}`);
  lines.push(`COUNT=${rows.length}`);
  return lines;
}

function renderReport(sources) {
  const stats = summarize(sources);
  const leaders = topRows(sources, 1);
  const top = leaders.length > 0 ? `${leaders[0].sourceId}:${leaders[0].revenue}` : "-";
  return [
    `SOURCES=${stats.count}`, `TOTAL=${stats.total}`, `TARGET=${stats.target}`,
    `ATTAIN_BPS=${stats.bps}`, `MEAN=${stats.mean}`, `MEDIAN=${stats.median}`,
    `P90=${stats.p90}`, `OUTLIERS=${stats.outliers}`,
    `ON_TARGET=${stats.onTarget}`, `BELOW_TARGET=${stats.below}`, `TOP=${top}`,
  ];
}

module.exports = { summarize, renderFilter, renderReport };
