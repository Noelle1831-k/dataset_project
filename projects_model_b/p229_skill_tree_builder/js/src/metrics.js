"use strict";

const { scoreOf } = require("./domain");

function median(sortedValues) {
  const count = sortedValues.length;
  if (count === 0) return 0;
  const middle = Math.floor(count / 2);
  if (count % 2 === 1) return sortedValues[middle];
  return Math.floor((sortedValues[middle - 1] + sortedValues[middle]) / 2);
}

function percentile90(sortedValues) {
  const count = sortedValues.length;
  if (count === 0) return 0;
  const index = Math.floor((9 * count + 9) / 10) - 1;
  return sortedValues[index];
}

function calculateReport(engine) {
  const nodes = engine.registry.allNodes();
  const counts = engine.registry.statusCounts();
  const total = nodes.length;
  const spent = engine.registry.spentPoints();
  const costs = nodes.map((node) => node.cost).sort((left, right) => left - right);
  const center = median(costs);
  let outliers = 0;
  let tierSum = 0;
  for (const value of costs) if (value > center * 2) outliers += 1;
  for (const node of nodes) tierSum += node.tier;
  return {
    nodes: total,
    maxed: counts.maxed,
    learned: counts.learned,
    locked: counts.locked,
    available: counts.available,
    budget: engine.budget,
    spent,
    left: engine.budget - spent,
    completionBp: total === 0 ? 0 : Math.floor((counts.maxed * 10000) / total),
    avgTierBp: total === 0 ? 0 : Math.floor((tierSum * 10000) / total),
    medianCost: center,
    p90Cost: percentile90(costs),
    outliers,
  };
}

function renderNode(node, status, missing) {
  const parent = node.prereq === null ? "NONE" : node.prereq;
  return `NODE id=${node.skillId} tier=${node.tier} cost=${node.cost} ` +
    `max=${node.maxRank} ranks=${node.ranks} status=${status} ` +
    `prereq=${parent} need=${missing} score=${scoreOf(node)}`;
}

function renderReport(values) {
  return `REPORT nodes=${values.nodes} maxed=${values.maxed} learned=${values.learned} ` +
    `locked=${values.locked} available=${values.available} budget=${values.budget} ` +
    `spent=${values.spent} left=${values.left} completion_bp=${values.completionBp} ` +
    `avg_tier_bp=${values.avgTierBp} median_cost=${values.medianCost} ` +
    `p90_cost=${values.p90Cost} outliers=${values.outliers}`;
}

module.exports = { calculateReport, renderNode, renderReport };
