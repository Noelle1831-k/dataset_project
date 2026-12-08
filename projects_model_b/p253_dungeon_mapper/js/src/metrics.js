"use strict";

const { KINDS, tileScore } = require("./domain");

function median(values) {
  if (values.length === 0) {
    return 0;
  }
  const ordered = values.slice().sort((one, two) => one - two);
  const middle = Math.floor(ordered.length / 2);
  if (ordered.length % 2 === 1) {
    return ordered[middle];
  }
  return Math.floor((ordered[middle - 1] + ordered[middle]) / 2);
}

function nearestRankP90(values) {
  if (values.length === 0) {
    return 0;
  }
  const ordered = values.slice().sort((one, two) => one - two);
  let index = Math.floor((9 * ordered.length - 1) / 10);
  if (index >= ordered.length) {
    index = ordered.length - 1;
  }
  return ordered[index];
}

function summarize(registry) {
  const tiles = registry.allTiles();
  const scores = [];
  const values = [];
  const risks = [];
  let scoreTotal = 0;
  let valueTotal = 0;
  let riskTotal = 0;
  let highRisk = 0;
  let isolated = 0;
  const kinds = {};
  for (const kind of KINDS) {
    kinds[kind] = 0;
  }
  for (const tile of tiles) {
    const links = registry.degree(tile.tileId);
    const exact = tileScore(tile, links);
    scores.push(exact);
    values.push(tile.value);
    risks.push(tile.risk);
    scoreTotal += exact;
    valueTotal += tile.value;
    riskTotal += tile.risk;
    if (tile.risk >= 60) {
      highRisk += 1;
    }
    if (links === 0) {
      isolated += 1;
    }
    kinds[tile.kind] += 1;
  }
  const count = tiles.length;
  return {
    count,
    used: registry.used,
    links: registry.links.size,
    valueTotal,
    riskAverage: count === 0 ? 0 : Math.floor(riskTotal / count),
    mean: count === 0 ? 0 : Math.floor(scoreTotal / count),
    median: median(scores),
    p90: nearestRankP90(scores),
    highRisk,
    isolated,
    kinds,
  };
}

function report(registry) {
  const stats = summarize(registry);
  const kindText = KINDS.map((kind) => `${kind}=${stats.kinds[kind]}`).join(" ");
  return [
    `REPORT cells=${stats.count} budget_used=${stats.used} links=${stats.links}`,
    `REPORT value_total=${stats.valueTotal} risk_avg=${stats.riskAverage}`,
    `REPORT score_mean=${stats.mean} score_median=${stats.median} score_p90=${stats.p90}`,
    `REPORT high_risk=${stats.highRisk} isolated=${stats.isolated}`,
    `REPORT kind ${kindText}`,
  ];
}

module.exports = { median, nearestRankP90, summarize, report };
