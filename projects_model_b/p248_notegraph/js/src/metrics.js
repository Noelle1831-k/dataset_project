"use strict";

const { readInt, requireArgs } = require("./lexer");
const { compareIds } = require("./search");

function mean(total, count) {
  return count === 0 ? 0 : Math.floor(total / count);
}

function median(sorted) {
  if (sorted.length === 0) {
    return 0;
  }
  return sorted[Math.floor((sorted.length - 1) / 2)];
}

function p90(sorted) {
  if (sorted.length === 0) {
    return 0;
  }
  const index = Math.floor((9 * sorted.length + 9) / 10) - 1;
  return sorted[Math.max(0, index)];
}

function evaluateMetrics(registry) {
  const nodes = Array.from(registry.nodes.values());
  const weights = nodes.map((node) => node.weight).sort((left, right) => left - right);
  const total = weights.reduce((sum, weight) => sum + weight, 0);
  const outliers = weights.filter((weight) => weight > 80).length;
  const stats = `STATS nodes=${nodes.length} edges=${registry.edgeCount()} ` +
    `weight_sum=${total} weight_mean=${mean(total, nodes.length)} ` +
    `weight_median=${median(weights)} weight_p90=${p90(weights)} outliers=${outliers}`;
  const ranked = [];
  for (const node of nodes) {
    const result = registry.influence(node);
    ranked.push({
      id: node.id, score: result.score, incoming: result.incoming, outgoing: result.outgoing
    });
  }
  ranked.sort((left, right) => {
    if (right.score !== left.score) {
      return right.score - left.score;
    }
    return compareIds(left.id, right.id);
  });
  return { stats, ranked };
}

function renderReport(registry, args) {
  requireArgs(args, ["limit"]);
  const limit = readInt(args, "limit", 3, 1, 10);
  const evaluated = evaluateMetrics(registry);
  const lines = [evaluated.stats];
  for (let index = 0; index < evaluated.ranked.length && index < limit; index += 1) {
    const item = evaluated.ranked[index];
    lines.push(`RANK rank=${index + 1} id=${item.id} score=${item.score} ` +
      `in=${item.incoming} out=${item.outgoing}`);
  }
  return lines;
}

module.exports = { mean, median, p90, evaluateMetrics, renderReport };
