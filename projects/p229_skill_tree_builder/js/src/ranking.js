"use strict";

function compareNodes(left, right) {
  if (left.power !== right.power) {
    return right.power - left.power;
  }
  if (left.cost !== right.cost) {
    return left.cost - right.cost;
  }
  return left.id - right.id;
}

function rankByPower(nodes) {
  const ranked = Array.from(nodes);
  ranked.sort(compareNodes);
  return ranked;
}

function rankLearned(state, limit) {
  const learned = [];
  for (const node of state.nodes.values()) {
    if (node.learned) {
      learned.push(node);
    }
  }
  const ranked = rankByPower(learned);
  return ranked.slice(0, Math.min(limit, ranked.length));
}

function strongestTwo(state) {
  const ranked = rankLearned(state, 2);
  if (ranked.length < 2) {
    return 0;
  }
  return ranked[0].power + ranked[1].power;
}

module.exports = { compareNodes, rankByPower, rankLearned, strongestTwo };
