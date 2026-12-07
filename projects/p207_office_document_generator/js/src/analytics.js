"use strict";

const query = require("./query");
const store = require("./store");

function totalUnits(state) {
  let total = 0;
  const pairs = query.allBlocks(state);
  for (let i = 0; i < pairs.length; i += 1) {
    total += store.blockCost(pairs[i].block.kind, pairs[i].block.units);
  }
  return total;
}

function blockCount(state) {
  let count = 0;
  const docs = query.docsInOrder(state);
  for (let i = 0; i < docs.length; i += 1) {
    count += docs[i].blocks.length;
  }
  return count;
}

function medianCost(costs) {
  if (costs.length === 0) {
    return 0;
  }
  const ordered = costs.slice();
  ordered.sort((a, b) => a - b);
  return ordered[Math.floor((ordered.length - 1) / 2)];
}

function outlierCount(costs, mean) {
  if (costs.length === 0) {
    return 0;
  }
  const limit = mean * 2;
  let count = 0;
  for (let i = 0; i < costs.length; i += 1) {
    if (costs[i] > limit) {
      count += 1;
    }
  }
  return count;
}

function summarize(state) {
  const docs = state.order.length;
  const blocks = blockCount(state);
  const units = totalUnits(state);
  const costs = query.blockCosts(state);
  const mean = docs > 0 ? Math.floor(units / docs) : 0;
  const blockMean = blocks > 0 ? Math.floor(units / blocks) : 0;
  return { docs: docs, blocks: blocks, units: units, mean: mean,
    median: medianCost(costs), outliers: outlierCount(costs, blockMean) };
}

function formatStats(stats) {
  return "STATS docs=" + stats.docs + " blocks=" + stats.blocks + " units=" + stats.units +
    " mean=" + stats.mean + " median=" + stats.median + " outliers=" + stats.outliers;
}

function typeBreakdown(state) {
  const result = [];
  const types = ["LETTER", "MEMO", "REPORT", "SLIDES"];
  for (let i = 0; i < types.length; i += 1) {
    result.push({ type: types[i], count: query.docsOfType(state, types[i]).length });
  }
  return result;
}

function largestDoc(state) {
  let best = null;
  const docs = query.docsInOrder(state);
  for (let i = 0; i < docs.length; i += 1) {
    const cost = store.docCost(docs[i]);
    if (best === null || cost > best.cost) {
      best = { id: docs[i].id, cost: cost };
    }
  }
  return best;
}

module.exports = { totalUnits, blockCount, medianCost, outlierCount,
  summarize, formatStats, typeBreakdown, largestDoc };
