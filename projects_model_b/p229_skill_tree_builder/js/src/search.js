"use strict";

const { scoreOf } = require("./domain");

function filterNodes(engine, tier, stateFilter) {
  const selected = [];
  for (const node of engine.registry.allNodes()) {
    if (tier !== null && node.tier !== tier) continue;
    const current = engine.nodeStatus(node);
    if (stateFilter !== "all" && current !== stateFilter) continue;
    selected.push(node);
  }
  return selected;
}

function topNodes(engine, limit) {
  const ranked = engine.registry.allNodes().filter((node) => node.ranks > 0);
  ranked.sort((left, right) => {
    if (scoreOf(left) !== scoreOf(right)) return scoreOf(right) - scoreOf(left);
    if (left.ranks !== right.ranks) return right.ranks - left.ranks;
    if (left.tier !== right.tier) return right.tier - left.tier;
    return left.skillId < right.skillId ? -1 : left.skillId > right.skillId ? 1 : 0;
  });
  return ranked.slice(0, limit);
}

module.exports = { filterNodes, topNodes };
