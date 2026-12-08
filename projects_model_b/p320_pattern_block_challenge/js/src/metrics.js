"use strict";
// Integer-only statistics and canonical report rendering.

function scaledMean(blocks) {
  if (blocks.length === 0) return 0;
  let total = 0;
  for (const block of blocks) total += block.area;
  return Math.floor(total * 100 / blocks.length);
}

function scaledMedian(blocks) {
  if (blocks.length === 0) return 0;
  const values = blocks.map((block) => block.area).sort((a, b) => a - b);
  const middle = Math.floor(values.length / 2);
  if (values.length % 2 === 1) return values[middle] * 100;
  return (values[middle - 1] + values[middle]) * 50;
}

function countOutliers(blocks, meanScaled) {
  let total = 0;
  for (const block of blocks) {
    if (block.area * 100 > 2 * meanScaled) total += 1;
  }
  return total;
}

function renderReport(game, blocks, hint, empty) {
  const target = game.rows * game.cols;
  const coverage = game.registry.coverage();
  const pct = target > 0 ? Math.floor(coverage * 10000 / target) : 0;
  const complete = coverage === target ? 1 : 0;
  let total = 0;
  for (const block of blocks) total += block.area;
  const mean = scaledMean(blocks);
  const median = scaledMedian(blocks);
  const outliers = countOutliers(blocks, mean);
  const lines = [];
  lines.push("REPORT level=" + game.level + " rows=" + game.rows + " cols=" + game.cols +
    " target=" + target + " coverage=" + coverage + " pct_bps=" + pct +
    " complete=" + complete + " placed=" + game.registry.placedCount() +
    " removed=" + game.registry.removedCount());
  lines.push("STAT filtered=" + blocks.length + " area_total=" + total +
    " mean_x100=" + mean + " median_x100=" + median + " outliers=" + outliers);
  if (hint) {
    if (empty === null) lines.push("HINT complete=1");
    else lines.push("HINT row=" + empty[0] + " col=" + empty[1] + " kind=tri rot=0");
  }
  for (const block of blocks) {
    lines.push("BLOCK id=" + block.id + " kind=" + block.kind + " status=" + block.status +
      " rot=" + block.rot + " row=" + block.row + " col=" + block.col +
      " area=" + block.area);
  }
  return lines;
}

module.exports = { scaledMean, scaledMedian, countOutliers, renderReport };
